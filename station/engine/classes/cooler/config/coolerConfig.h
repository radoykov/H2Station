#pragma once
#include "nlohmann/json.hpp"

namespace softwareConfig {
    struct CoolerStruct {
        std::string name;
        std::string mqId;
        float max_temperature;
        float min_temperature;
    };

    struct CoolerData {
        float temperature;
        float flow;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::CoolerStruct, name, mqId, min_temperature, max_temperature);
}
