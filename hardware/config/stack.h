#pragma once
//Exposed from hardware in reality have to be ip, ip in modebus
//constants only not inital values
namespace hardwareConfig {
    typedef struct {
        int cellCount;
        float cellActiveArea;

        float thermoneutralVoltage;
        float thermalCapacitance;
        float thermalResistance;
        float coolantTemperature;
        float min_operating_temperature;
        float max_operating_temperature;
    } CellStackStructure;
};