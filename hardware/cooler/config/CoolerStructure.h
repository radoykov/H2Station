#pragma once
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct CoolerStructure {
        float max_operating_temperature;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::CoolerStructure, max_operating_temperature);
}
