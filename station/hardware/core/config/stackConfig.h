#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    // Physical constants of a stack; the initial state is derived from them
    struct CellStackStructure {
        std::string mqId;
        int cellCount;
        int cellActiveArea; // cm2, one cell

        float thermoneutralVoltage; // V per cell
        float thermalCapacitance; // J/K
        float passiveCooling; // W/K lost with the coolant pump off
        float coolantCooling; // additional W/K per L/min of coolant
        float initial_temperature; // deg C, also the temperature of the surroundings
        float max_temperature; // deg C, upper end of the model
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::CellStackStructure, mqId, cellCount, cellActiveArea,
                                       thermoneutralVoltage, thermalCapacitance, passiveCooling, coolantCooling,
                                       initial_temperature, max_temperature)
}
