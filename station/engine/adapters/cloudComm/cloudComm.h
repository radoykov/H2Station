#pragma once
#include "ports/iCloudComm.h"
#include <mqtt/async_client.h>
#include <functional>
#include <string>
#include <chrono>
#include <iostream>

namespace adapters {
    /**
     * @brief Paho MQTT implementation of ICloudComm.
     */
    class CloudComm : public ports::ICloudComm, public virtual mqtt::callback, public virtual mqtt::iaction_listener {
    private:
        std::string serverUri;
        std::string clientId;

        mqtt::async_client client;
        mqtt::connect_options connOpts;

        /** Registered by EngineCore to route inbound commands. */
        std::function<bool(const std::string &, const std::string &)> commandHandler;

        void connected(const std::string &) override {
            std::cout << "[CloudComm] MQTT connected to " << serverUri << '\n';
        }

        void connection_lost(const std::string &cause) override {
            std::cout << "[CloudComm] Connection lost: " << cause << '\n';
        }

        void message_arrived(mqtt::const_message_ptr msg) override;

        void delivery_complete(mqtt::delivery_token_ptr) override {
        }

        void on_success(const mqtt::token &) override {
        }

        void on_failure(const mqtt::token &) override {
            std::cout << "[CloudComm] MQTT operation failed\n";
        }

    public:
        /**
         * @param uri      Broker URI, e.g. "tcp://broker.example.com:1883"
         * @param clientId Unique client identifier
         */
        CloudComm(const std::string &uri, const std::string &id);

        ~CloudComm() override;

        void start() override;

        void stop() override;

        void publish(const std::string &topic, const std::string &payload, int qos = 1) override;

        void setCommandHandler(
            std::function<bool(const std::string &, const std::string &)> handler) override {
            commandHandler = std::move(handler);
        }
    };
}
