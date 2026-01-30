#pragma once
#include <string>
//exposed from hardware
//in reality have to be ip, ip in modebus,
//but now I use it for data needed from simulation
namespace softwareConfig {
    typedef struct {
        std::string name;
    } StackStructure;
}
