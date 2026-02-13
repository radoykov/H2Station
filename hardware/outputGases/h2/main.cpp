#include "h2.h"
#include "iostream"
#include "../../jsonTools/read.h"
#include "./config/H2Structure.h"
/**
 * Start point for water tank
 * @param argc 1
 * @param argv File configuragion name
 */
int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\outputGases\\h2\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::H2Structure>(path.c_str());
    auto h2Tank = hardware::H2Tank(std::move(res));
    // h2Tank.startSim(std::chrono::seconds(1));
    std::cout << h2Tank.getPressure() << std::endl;
}
