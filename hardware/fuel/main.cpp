#include <iostream>
#include "./water.h"
#include "./waterConfig.h"
#include "config/read.h"

/**
 * Start point for water tank
 * @param argc 2
 * @param argv File configuragion name
 */
int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\fuel\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::WaterStructure>(path.c_str());

    auto tank = hardware::Water(std::move(res));
    while (true) {
        std::cout << "Working " << tank.getTemperature() << std::endl;
    }

    return 0;
}
