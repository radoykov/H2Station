#pragma once
#include <string>
//exposed from hardware
//in reality have to be ip, ip in modebus,
//but now I use it for data needed from simulation
namespace softwareConfig {
    struct StackStruct {
        std::string name;
        float min_operating_temperature;
        float max_operating_temperature;
        float min_current;
        float max_current;
        float min_voltage;
        float max_voltage;
    };
}
