#pragma once
#include "nlohmann/json.hpp"

namespace softwareConfig {
    struct H2Struct {
        std::string name;
        std::string mqId;
        float min_outer_pressure;
        float max_outer_pressure;
        float min_inner_pressure;
        float max_inner_pressure;
        float min_temperature;
        float max_temperature;
        float min_valve_pos;
        float max_valve_pos;
    };

    struct HydrogenData {
        double outerPressure;
        double innerPressure;
        float temperature;
        float valvePos;
    };


    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::H2Struct, name, mqId, min_outer_pressure, max_outer_pressure,
                                       min_inner_pressure, max_inner_pressure, min_temperature, max_temperature, min_valve_pos, max_valve_pos);
}
