#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    // Physical constants of a stack; the initial state is derived from them
    struct CellStackStructure {
        int cellCount;
        int cellActiveArea; // cm2

        float thermoneutralVoltage;
        float thermalCapacitance;
        float thermalResistance; // between the stack and the coolant
        float coolantTemperature;
        float min_operating_temperature;
        float max_operating_temperature;
        float initial_temperature;
        std::string serialNumber;
        std::string mqId;
        float k_cooling;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::CellStackStructure, cellCount, cellActiveArea,
                                       thermoneutralVoltage, thermalCapacitance, thermalResistance, coolantTemperature,
                                       min_operating_temperature, max_operating_temperature, initial_temperature,
                                       serialNumber, mqId, k_cooling)
}
