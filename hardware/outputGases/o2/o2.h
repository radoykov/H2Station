#pragma once
#include "config/O2Structure.h"

namespace hardware {
    class O2Tank{
    private:
        double mass;           // kg
        double pressure;       // bar
        double temperature;    // deg C
        std::unique_ptr<hardwareConfig::O2Structure> config;
    public:
        O2Tank();
        explicit O2Tank(std::unique_ptr<hardwareConfig::O2Structure> config);
        ~O2Tank();
    };
}
