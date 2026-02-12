#pragma once
#include "nlohmann/json.hpp"
namespace hardwareConfig {
    typedef struct {
        float cellActiveArea;

    } WaterStructure;

    //Specification for reading JSON format
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::WaterStructure, cellActiveArea)
}
