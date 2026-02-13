#include "./cooler.h"
#include "iostream"
#include "./config/CoolerStructure.h"
#include "jsonTools/read.h"

/**
 * Start point for water tank
 * @param argc 2
 * @param argv File configuragion name, path
 */
int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\cooler\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::CoolerStructure>(path.c_str());

    auto cooler = hardware::Cooler(std::move(res));

    std::cout << cooler.getStatus() << std::endl;
    return 0;
}
