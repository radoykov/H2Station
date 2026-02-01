#pragma once
#include <string>

namespace softwareConfig {
    struct WaterStruct {
        std::string name;
        float min_temperature;
        float ideal_temperature_min;
        float ideal_temperature_max;
        float max_temperature;
        float min_level;
    };
}
