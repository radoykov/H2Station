#pragma once
#include "telemetry.pb.h"

namespace ports {
    /**
     * @brief Read-only port for live sensor data.
     */
    class IMetrics {
    public:
        virtual ~IMetrics() = default;

        //Gets coresponding structure
        virtual std::pair<std::string, interface::telemetry::TelemetryEnvelope> get() = 0;
    };
}
