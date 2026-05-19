#pragma once
#include <string>
#include <thread>
#include <memory>
#include <zmq_addon.hpp>
#include "ports/iMetrics.h"

namespace adapters {
    class Metrics final : public ports::IMetrics {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        float connectionOrBindTime;

    public:
        Metrics()
            : ctx(1), socket(ctx, zmq::socket_type::sub) {
            connectionOrBindTime = 500;
        }

        ~Metrics() override { stop(); }

        void initCommunication(const std::string &port) {
            socket.set(zmq::sockopt::subscribe, "");
            socket.bind("tcp://127.0.0.1:" + port);
            //Wait for connection
            std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));
        }

        void stop() {
            socket.close();
        }

        std::pair<std::string, interface::telemetry::TelemetryEnvelope> get() override {
            interface::telemetry::TelemetryEnvelope envelope{};

            zmq::message_t id, payload;
            if (!socket.recv(id, zmq::recv_flags::dontwait)) return {"", envelope};
            if (!id.more()) return {"", envelope};
            if (!socket.recv(payload, zmq::recv_flags::none)) return {"", envelope};

            const std::string topic(static_cast<char *>(id.data()), id.size());

            if (topic.find("stack") != std::string::npos) {
                envelope.mutable_stack()->ParseFromArray(payload.data(), payload.size());
            } else if (topic.find("fuel") != std::string::npos) {
                envelope.mutable_fuel()->ParseFromArray(payload.data(), payload.size());
            } else if (topic.find("cooler") != std::string::npos) {
                envelope.mutable_cooler()->ParseFromArray(payload.data(), payload.size());
            } else if (topic.find("hyd") != std::string::npos) {
                envelope.mutable_hydrogen()->ParseFromArray(payload.data(), payload.size());
            } else if (topic.find("oxy") != std::string::npos) {
                envelope.mutable_oxygen()->ParseFromArray(payload.data(), payload.size());
            }

            return {topic, envelope};
        }
    };
}
