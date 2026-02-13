#include "iostream"
#include "o2.h"
#include "../../jsonTools/read.h"
#include "./config/O2Structure.h"
/**
 * Start point for water tank
 * @param argc 2
 * @param argv File configuragion name, path
 */
int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\outputGases\\o2\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::O2Structure>(path.c_str());
    auto h2Tank = hardware::O2Tank(std::move(res));

    std::cout << h2Tank.getTimeInterval().count() << std::endl;
}
