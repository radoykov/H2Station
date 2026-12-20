#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct CoolerStructure {
        std::string serialNumber;
        std::string mqId;
        float max_operating_temperature;
        float initial_temperature;
        float stack_t_initial;
        float min_operating_temperature;
        float k_exchange;
        float k_cooling;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::CoolerStructure, serialNumber, mqId, max_operating_temperature,
                                       initial_temperature, stack_t_initial, min_operating_temperature, k_exchange,
                                       k_cooling)
}
