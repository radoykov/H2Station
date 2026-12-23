#pragma once
#include "telemetry.pb.h"

namespace ports {
    /**
     * @brief Read-only port for live sensor data.
     */
    class IHardwareMetrics {
    public:
        virtual ~IHardwareMetrics() = default;

        /** @brief Next (moduleId, telemetry) pair; the id is empty when nothing is queued. */
        virtual std::pair<std::string, interface::telemetry::TelemetryEnvelope> get() = 0;
    };
}
