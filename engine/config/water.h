#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace softwareConfig {
    struct WaterStruct {
        std::string name;
        std::string mqId;
        float min_temperature;
        float ideal_temperature_min;
        float ideal_temperature_max;
        float max_temperature;
        float min_level;
    };

    struct FuelData {
        float level;
        float temperature;
        float flow;
        float pressure;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::WaterStruct, name, mqId, min_temperature, ideal_temperature_min,
                                       ideal_temperature_max, max_temperature, min_level)
}
