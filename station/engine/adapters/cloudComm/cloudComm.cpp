#include "cloudComm.h"
#include "core/cloudTopics.h"
#include "core/logger.h"

namespace {
    constexpr int kCommandQos = 1; // commands must be delivered
    constexpr auto kConnectRetry = std::chrono::seconds(5);
    // Just under the engine's inventory heartbeat, which drives publish()
    constexpr auto kOnlinePeriod = std::chrono::seconds(9);
}

adapters::CloudComm::CloudComm(CloudCommConfig cfg)
    : config(std::move(cfg)),
      commandTopic(core::cloud::commandFilter(config.stationId)),
      adminTopic(core::cloud::adminTopic(config.stationId)),
      statusTopic(core::cloud::statusTopic(config.stationId)),
      client(config.uri, config.stationId),
      outbox(config.offlineCapacity, config.offlineMaxAge) {
    // Persistent session so the broker keeps QoS-1 commands across short drops.
    connOpts.set_clean_session(false);
    connOpts.set_keep_alive_interval(20);
    connOpts.set_connect_timeout(5);
    connOpts.set_automatic_reconnect(true);

    // This account may only use stations/{stationId}/... topics.
    if (!config.username.empty()) {
        connOpts.set_user_name(config.username);
        connOpts.set_password(config.password);
    }

    if (config.usesTls()) {
        mqtt::ssl_options ssl;
        if (!config.caFile.empty()) ssl.set_trust_store(config.caFile);
        ssl.set_enable_server_cert_auth(true); // reject certificates the CA did not sign
        ssl.set_verify(true);                  // and ones issued for another host name
        connOpts.set_ssl(std::move(ssl));
    }

    // Last Will: if we drop, the cloud sees a retained "offline".
    connOpts.set_will(mqtt::will_options(statusTopic, std::string("offline"),
                                         kCommandQos, /*retained=*/true));

    client.set_callback(*this);
}

adapters::CloudComm::~CloudComm() {
    stop();
}

void adapters::CloudComm::start() {
    tryConnect();
}

void adapters::CloudComm::tryConnect() {
    // Paho only auto-reconnects after a first success, so retry that one here.
    if (everConnected || connected_) return;

    const auto now = std::chrono::steady_clock::now();
    if (pendingConnect) {
        try {
            if (!pendingConnect->try_wait()) return; // still in progress
        } catch (const mqtt::exception &e) {
            core::log::warn("[CloudComm] connect to {} failed: {}", config.uri, e.what());
        }
        pendingConnect.reset();
    }
    if (now < nextConnectAttempt) return;
    nextConnectAttempt = now + kConnectRetry;

    try {
        pendingConnect = client.connect(connOpts); // async: never blocks the control loop
    } catch (const mqtt::exception &e) {
        core::log::warn("[CloudComm] connect to {} could not start: {}", config.uri, e.what());
    }
}

void adapters::CloudComm::stop() {
    try {
        if (client.is_connected()) {
            flushOutbox();

            // Graceful "offline" overrides the retained Will.
            auto msg = mqtt::make_message(statusTopic, "offline");
            msg->set_qos(kCommandQos);
            msg->set_retained(true);
            client.publish(msg)->wait();

            client.unsubscribe(commandTopic)->wait();
            client.unsubscribe(adminTopic)->wait();
            client.disconnect()->wait();
        }
    } catch (const mqtt::exception &e) {
        core::log::error("[CloudComm] stop: {}", e.what());
    }
    connected_ = false;
}

void adapters::CloudComm::connected(const std::string &) {
    connected_ = true;
    everConnected = true;
    core::log::info("[CloudComm] connected to {} as {}{}", config.uri, config.stationId,
                  config.usesTls() ? " (TLS)" : "");

    // Runs on every (re)connect; buffered messages go out on the next publish().
    client.subscribe(commandTopic, kCommandQos);
    client.subscribe(adminTopic, kCommandQos);

    auto online = mqtt::make_message(statusTopic, "online");
    online->set_qos(kCommandQos);
    online->set_retained(true);
    client.publish(online);
}

void adapters::CloudComm::connection_lost(const std::string &cause) {
    connected_ = false;
    core::log::warn("[CloudComm] connection lost{}; buffering up to {} messages until it is back",
                  cause.empty() ? "" : ": " + cause, config.offlineCapacity);
}

void adapters::CloudComm::message_arrived(mqtt::const_message_ptr msg) {
    const std::string topic = msg->get_topic();
    const std::string payload = msg->to_string();

    bool accepted = false;
    if (commandHandler) {
        accepted = commandHandler(topic, payload);
    }

    // ACK back to the cloud on stations/{id}/ack/{moduleId}.
    const std::string moduleId = core::cloud::moduleIdFromTopic(topic);
    auto ack = mqtt::make_message(core::cloud::ackTopic(config.stationId, moduleId),
                                  accepted ? "OK" : "FAILED");
    ack->set_qos(kCommandQos);
    client.publish(ack);
}

void adapters::CloudComm::publish(const std::string &topic,
                                  const std::string &payload, int qos, bool retained) {
    tryConnect();
    {
        std::lock_guard lock(outboxMtx);
        // Always queue first, so new data never overtakes buffered data.
        outbox.push({topic, payload, qos, retained, std::chrono::steady_clock::now()});
        if (!connected_ && !overflowWarned && outbox.size() == outbox.capacity()) {
            core::log::warn("[CloudComm] offline buffer full ({} messages), dropping the oldest",
                          outbox.capacity());
            overflowWarned = true;
        }
    }
    if (connected_) {
        flushOutbox();
        announceOnline();
    }
}

void adapters::CloudComm::announceOnline() {
    const auto now = std::chrono::steady_clock::now();
    if (now - lastAnnounced < kOnlinePeriod) return;
    lastAnnounced = now;

    try {
        // QoS 0: Paho never resends it, so it can't show up late.
        client.publish(mqtt::make_message(statusTopic, "online", 0, /*retained=*/true));
    } catch (const mqtt::exception &e) {
        core::log::warn("[CloudComm] online heartbeat skipped: {}", e.what());
    }
}

void adapters::CloudComm::flushOutbox() {
    std::lock_guard lock(outboxMtx);
    outbox.dropExpired(std::chrono::steady_clock::now());

    const std::size_t backlog = outbox.size();
    while (!outbox.empty()) {
        const auto &next = outbox.front();
        try {
            auto msg = mqtt::make_message(next.topic, next.payload);
            msg->set_qos(next.qos);
            msg->set_retained(next.retained);
            client.publish(msg); // fire-and-forget; do not block the control loop
        } catch (const mqtt::exception &e) {
            // Link dropped mid-flush: keep the rest, in order, for the next connect.
            core::log::warn("[CloudComm] publish failed ({}), {} messages kept for retry",
                          e.what(), outbox.size());
            return;
        }
        outbox.pop();
    }

    const auto dropped = outbox.droppedTotal() - droppedReported;
    if (backlog > 1 || dropped > 0) {
        core::log::info("[CloudComm] replayed {} buffered messages after reconnect ({} dropped while offline)",
                      backlog, dropped);
    }
    droppedReported = outbox.droppedTotal();
    overflowWarned = false;
}

bool adapters::CloudCommConfig::usesTls() const {
    return uri.rfind("ssl://", 0) == 0 || uri.rfind("mqtts://", 0) == 0;
}

void adapters::CloudComm::delivery_complete(mqtt::delivery_token_ptr) {}

void adapters::CloudComm::setCommandHandler(CommandHandler handler) {
    commandHandler = std::move(handler);
}

bool adapters::CloudComm::isConnected() const { return connected_.load(); }
