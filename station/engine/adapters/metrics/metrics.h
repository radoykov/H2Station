#pragma once
#include <string>
#include <zmq_addon.hpp>
#include "ports/iHardwareMetrics.h"

namespace adapters {
    class Metrics : public ports::IHardwareMetrics {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        float connectionOrBindTime;

    public:
        Metrics();

        ~Metrics() override;

        void initCommunication(const std::string &port);

        void stop();

        std::pair<std::string, interface::telemetry::TelemetryEnvelope> get() override;
    };
}
