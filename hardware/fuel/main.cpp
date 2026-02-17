#include <iostream>
#include "./water.h"
#include "./config/waterConfig.h"
#include "jsonTools/read.h"
#include <thread>
#include "messageQueues/telemetry.h"
/**
 * Start point for water tank
 * @param argc 2
 * @param argv File (configuragion name), tcp port e.g. 5000, id
 */
int main(int argc, char *argv[]) {
    if (argc < 3) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\fuel\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::WaterStructure>(path.c_str());

    auto tank = hardware::Water(argv[3], std::move(res));
    std::cout << "HI";
    tank.telemetryCommunication->startTransmittingTelemetry("5000");
    while (true) {
        std::cout <<"pesho" << std::endl;
        tank.updateObj();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    tank.telemetryCommunication->send();
    }

    return 0;
}
