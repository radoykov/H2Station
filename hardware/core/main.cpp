#include <iostream>
#include <zmq_addon.hpp>
#include "./stack.h"
#include "./config/stackConfig.h"
#include "jsonTools/read.h"
#include "stack.pb.h"
#include "fuel.pb.h"
/**
 * Start point for water tank
 * @param argc 2
 * @param argv File configuragion name, path
 */
int main(int argc, char *argv[]) {
    if (argc < 3) return 1; /*
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\core\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::CellStackStructure>(path.c_str());

    auto stack = hardware::CellStack(std::move(res));
    stack.setCurrent(1.79);
    std::cout << "Working " << stack.getVoltage() << stack.getCurrent() << std::endl;
    stack.startSim(std::chrono::seconds(1));
    while (true) {
        std::cout << stack.getTemperature() << std::endl;
    }*/

    //MQ

    return 0;
}
