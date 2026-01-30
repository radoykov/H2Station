#pragma once

//Exposed from hardware in reality have to be ip, ip in modebus
namespace hardwareConfig {
    typedef struct {
        int cellCount;
        float cellActiveArea;

        float cellVoltage;
        float thermoneutralVoltage;
        float thermalCapacitance;
        float thermalResistance;
        float coolantTemperature;
        float min_operating_temperature;
        float max_operating_temperature;
    } CellStackStructure;
};