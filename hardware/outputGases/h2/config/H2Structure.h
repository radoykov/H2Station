#pragma once
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct H2Structure {
        float temperature;
        float capacity;
        float pressure;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::H2Structure, temperature, capacity, pressure)
}
