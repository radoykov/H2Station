#pragma once
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    struct OxygenStructure {
        std::string serialNumber;
        std::string mqId;
        float temperature;
        float capacity;
        float pressure;
        int min_outer_pressure;
        int max_outer_pressure;
        int min_inner_pressure;
        int max_inner_pressure;
        float temp_gain;
        double outer_pressure_gain;
        double inner_pressure_gain;
        double k_loose;
        float temp_cooling_gain;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::OxygenStructure, serialNumber, mqId, temperature, capacity,
    pressure,min_outer_pressure, max_outer_pressure, min_inner_pressure,
    max_inner_pressure, temp_gain, outer_pressure_gain, inner_pressure_gain, k_loose, temp_cooling_gain);
}
