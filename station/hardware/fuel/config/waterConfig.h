#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct WaterStructure {
        std::string mqId;
    };

    //Specification for reading JSON format
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::WaterStructure, mqId)
}
