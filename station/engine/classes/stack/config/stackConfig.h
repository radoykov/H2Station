#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace softwareConfig {
    struct StackStruct {
        std::string name;
        std::string mqId;
        float min_temperature;
        float max_temperature;
        float min_operating_temperature;
        float max_operating_temperature;
        float min_current_density;
        float max_current_density;
        float min_voltage;
        float max_voltage;
        int cell_count; // series cells; reported voltage is the stack total
    };

    struct StackData {
        float temperature;
        float currentDensity;
        float current;
        float voltage;
    };


    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::StackStruct, name, mqId, min_temperature, max_temperature,
                                       min_operating_temperature, max_operating_temperature, min_current_density, max_current_density,
                                       min_voltage, max_voltage, cell_count);
}
