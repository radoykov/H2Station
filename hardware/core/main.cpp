#include <iostream>
#include "./stack.h"
#include "./config/stackConfig.h"
#include "jsonTools/read.h"
/**
 * Start point for water tank
 * @param argc 2
 * @param argv File configuragion name, port
 */
int main(int argc, char *argv[]) {
    if (argc < 3) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\core\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::CellStackStructure>(path.c_str());
    //Create obj
    auto stack = hardware::CellStack(std::move(res));
    stack.telemetryCommunication.startTransmittingTelemetry(argv[2]);
    if (!stack.sync.initSynchronizer(argv[3])) return 1;
    stack.update.initUpdate(std::chrono::milliseconds(100));

    std::cout << "Stack menu : " << std::endl;
    std::cout << "1) Set voltage" << std::endl;
    std::cout << "2) Set current" << std::endl;
    std::cout << "3) Set temperature" << std::endl;
    std::cout << "4) Start transmitting telemetry data" << std::endl;
    std::cout << "5) Stop transmitting telemetry data" << std::endl;
    stack.setCurrent(2);

    while (true) {
        std::cout << stack.getCurrent() << std::endl;
        stack.sync.checkForMsg();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return 0;
}
