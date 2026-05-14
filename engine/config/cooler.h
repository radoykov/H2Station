#pragma once
#include "nlohmann/json.hpp"

namespace softwareConfig {
    struct CoolerStruct {
        std::string name;
        std::string mqId;
        float max_operating_temperature;
        float min_operating_temperature;
    };

    struct CoolerData {
        float temperature;
        float flow;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::CoolerStruct, name, mqId, max_operating_temperature,
                                       min_operating_temperature);
}
