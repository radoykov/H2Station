#pragma once
#include "nlohmann/json.hpp"
//Exposed from hardware in reality have to be ip, ip in modebus
//constants only not inital values
namespace hardwareConfig {
    struct CellStackStructure {
        int cellCount;
        float cellActiveArea;

        float thermoneutralVoltage;
        float thermalCapacitance;
        float thermalResistance;
        float coolantTemperature;
        float min_operating_temperature;
        float max_operating_temperature;
        float initial_temperature;
        std::string serialNumber;
        std::string mqId;
    };

    //Specification for reading JSON format
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::CellStackStructure, cellCount, cellActiveArea,
                                       thermoneutralVoltage, thermalCapacitance, thermalResistance, coolantTemperature,
                                       min_operating_temperature, max_operating_temperature, initial_temperature, serialNumber, mqId);
};
