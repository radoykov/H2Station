#pragma once
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct OxygenStructure {
        std::string serialNumber;
        std::string mqId;
        float temperature;
        float capacity;
        float pressure;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::OxygenStructure, serialNumber, mqId, temperature, capacity, pressure);
}
