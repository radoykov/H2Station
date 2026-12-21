#pragma once
#include <memory>
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct Timer {
        // All intervals are in milliseconds
        float sync;
        float simulation;
        float telemetry;
        float commands;
        float terminal;
        float connectionOrBind;
        float pollMsgs;
        // Simulation speed multiplier (>1 = faster physics). Defaults to 1.0 when absent.
        double speedFactor = 1.0;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(hardwareConfig::Timer, sync, simulation, telemetry, commands,
                                                    terminal, connectionOrBind, pollMsgs, speedFactor)
}

namespace timer {
    /**
     * @brief Shared timing settings of all hardware processes, loaded from timer.json.
     */
    class Timer {
    public:
        std::unique_ptr<hardwareConfig::Timer> data;

        Timer();
    };
}
