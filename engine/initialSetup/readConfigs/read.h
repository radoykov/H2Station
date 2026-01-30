#pragma once
#include "../nlohmann/json.hpp"
#include "config/stack/composed.h"
#include "config/stack/stack.h"
#include "config/stack/structure.h"

std::vector<Composed> read();

namespace softwareConfig {
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::StackStructure, name)
};

namespace hardwareConfig {
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::CellStackStructure, cellCount, cellActiveArea, cellVoltage,
                                       thermoneutralVoltage, thermalCapacitance, thermalResistance, coolantTemperature,
                                       min_operating_temperature, max_operating_temperature)
};