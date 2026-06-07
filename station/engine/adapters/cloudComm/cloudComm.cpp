#include "cloudComm.h"

adapters::CloudComm::CloudComm(const std::string &uri, const std::string &id)
    : serverUri(uri), clientId(id), client(serverUri, clientId) {
    connOpts.set_clean_session(true);
    client.set_callback(*this);
}

adapters::CloudComm::~CloudComm() {
    stop();
}

void adapters::CloudComm::start() {
    client.connect(connOpts)->wait();
    // Subscribe to all inbound command topics
    client.subscribe("station/command/#", 1)->wait();
}

void adapters::CloudComm::stop() {
    try {
        if (client.is_connected()) {
            client.unsubscribe("station/command/#")->wait();
            client.disconnect()->wait();
        }
    } catch (...) {}
}

void adapters::CloudComm::publish(const std::string &topic,
                                   const std::string &payload,
                                   int qos) {
    auto msg = mqtt::make_message(topic, payload);
    msg->set_qos(qos);
    client.publish(msg)->wait_for(std::chrono::milliseconds(1000));
}

void adapters::CloudComm::message_arrived(mqtt::const_message_ptr msg) {
    const auto topic   = msg->get_topic();
    const auto payload = msg->to_string();

    bool success = false;
    if (commandHandler) {
        success = commandHandler(topic, payload);
    }

    // Derive ACK topic: station/command/<module> -> station/ack/<module>
    std::string ackTopic = topic;
    const std::string needle = "command";
    const auto pos = ackTopic.find(needle);
    if (pos != std::string::npos) {
        ackTopic.replace(pos, needle.size(), "ack");
    }

    publish(ackTopic, success ? "OK" : "FAILED", 1);
}