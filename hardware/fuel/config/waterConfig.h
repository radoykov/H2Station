#pragma once
#include "nlohmann/json.hpp"
namespace hardwareConfig {
    struct WaterStructure{
        float cellActiveArea;
    };

    //Specification for reading JSON format
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::WaterStructure, cellActiveArea)
}
