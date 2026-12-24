#pragma once
#include "ports/iCloudComm.h"
#include "offlineBuffer.h"
#include <mqtt/async_client.h>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <mutex>
#include <string>

namespace adapters {
    /** @brief Connection settings for the station's broker link (see main.cpp for the env vars). */
    struct CloudCommConfig {
        std::string uri = "tcp://localhost:1883"; ///< "ssl://host:8883" for TLS
        std::string stationId = "station-01";     ///< MQTT client id and {id} topic segment
        std::string username;                     ///< broker account; its permissions are tied to stationId
        std::string password;
        std::string caFile;                       ///< PEM CA for TLS; empty = system trust store
        std::size_t offlineCapacity = 5000;       ///< messages kept while disconnected
        std::chrono::seconds offlineMaxAge{600};  ///< older buffered messages are dropped

        bool usesTls() const;
    };

    /**
     * @brief Paho MQTT implementation of ICloudComm: telemetry up, commands down.
     *
     *   - connects in the background (optionally over TLS), never blocking the control loop
     *   - while offline, buffers messages and replays them in order on reconnect
     *   - Last Will on stations/{id}/status tells the cloud when we drop
     */
    class CloudComm : public ports::ICloudComm,
                      public virtual mqtt::callback {
    private:
        CloudCommConfig config;
        std::string commandTopic; // wildcard subscription
        std::string adminTopic;   // management channel subscription
        std::string statusTopic;  // retained online/offline

        mqtt::async_client client;
        mqtt::connect_options connOpts;

        CommandHandler commandHandler;
        std::atomic<bool> connected_{false};
        std::atomic<bool> everConnected{false};

        // Initial-connect retry state; only touched from the engine thread.
        mqtt::token_ptr pendingConnect;
        std::chrono::steady_clock::time_point nextConnectAttempt{};

        // Last "online" heartbeat; only touched from the engine thread.
        std::chrono::steady_clock::time_point lastAnnounced{};

        // Flushed on the engine thread only, so it cannot deadlock with Paho's locks.
        std::mutex outboxMtx;
        OfflineBuffer outbox;
        std::uint64_t droppedReported{0};
        bool overflowWarned{false};

        void tryConnect();

        void flushOutbox();

        /** Repeat "online": RabbitMQ does not send retained messages to wildcard subscribers. */
        void announceOnline();

        // mqtt::callback overrides (called on Paho's network thread)
        void connected(const std::string &cause) override;

        void connection_lost(const std::string &cause) override;

        void message_arrived(mqtt::const_message_ptr msg) override;

        void delivery_complete(mqtt::delivery_token_ptr) override;

    public:
        explicit CloudComm(CloudCommConfig config);

        ~CloudComm() override;

        /** Begin connecting; returns immediately, the link comes up in the background. */
        void start() override;

        void stop() override;

        /** Send now or buffer while offline; also drives the connect retry and heartbeat. */
        void publish(const std::string &topic,
                     const std::string &payload, int qos = 1, bool retained = false) override;

        void setCommandHandler(CommandHandler handler) override;

        bool isConnected() const override;
    };
}
