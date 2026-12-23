#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    // Shared by the hydrogen and oxygen output tanks
    struct GasTankStructure {
        std::string mqId;
        float temperature; // initial and surrounding, deg C
        float capacity; // kg of gas held at max_pressure
        float pressure; // initial inner pressure, bar
        float max_pressure; // bar
        float outer_pressure_gain; // bar in front of the valve per g/s it holds back
        float temp_gain; // deg C per g/s flowing in
        float temp_cooling_gain; // deg C per g/s drawn for refueling
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::GasTankStructure, mqId, temperature, capacity, pressure,
                                       max_pressure, outer_pressure_gain, temp_gain, temp_cooling_gain)
}
