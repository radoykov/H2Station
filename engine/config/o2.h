#pragma once
#include "nlohmann/json.hpp"

namespace softwareConfig {
    struct O2Struct {
        int max_pressure;
        float max_leaking_pressure;
    };
}
