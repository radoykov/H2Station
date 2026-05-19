#pragma once
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct Timer {
        //In milliseconds
        float sync;
        float simulation;
        float telemetry;
        float commands;
        float terminal;
        float connectionOrBind;
        float pollMsgs;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::Timer, sync, simulation, telemetry, commands, terminal,
                                       connectionOrBind, pollMsgs)
}

namespace timer {
    class Timer {
    private:

    public:
        std::unique_ptr<hardwareConfig::Timer> data;

        Timer();

        ~Timer();
    };
};
