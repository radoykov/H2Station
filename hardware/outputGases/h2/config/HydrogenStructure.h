#pragma once
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct HydrogenStructure {
        float temperature;
        float capacity;
        float pressure;
        std::string serialNumber;
        std::string mqId;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::HydrogenStructure, temperature, capacity, pressure, serialNumber, mqId)
}
