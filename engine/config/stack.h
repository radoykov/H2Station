#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace softwareConfig {
    struct StackStruct {
        std::string name;
        std::string mqId;
        float min_operating_temperature;
        float max_operating_temperature;
        float min_current;
        float max_current;
        float min_voltage;
        float max_voltage;
    };

    struct StackData {
        float temperature;
        float currentDensity;
        float current;
        float voltage;
    };


    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::StackStruct, name, min_operating_temperature,
                                       max_operating_temperature, min_current, max_current, min_voltage, max_voltage);
}
