#pragma once
#include "nlohmann/json.hpp"

namespace softwareConfig {
    struct H2Struct {
        int max_pressure;
        float max_leaking_pressure;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::H2Struct, max_pressure, max_leaking_pressure)
}
