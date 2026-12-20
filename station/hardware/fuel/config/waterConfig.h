#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct WaterStructure {
        std::string serialNumber;
        std::string mqId;
        float cellActiveArea;
    };

    //Specification for reading JSON format
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::WaterStructure, serialNumber, mqId, cellActiveArea)
}
