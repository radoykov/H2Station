#pragma once
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct O2Structure {
        float temperature;
        float capacity;
        float pressure;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::O2Structure, temperature, capacity, pressure);
}
