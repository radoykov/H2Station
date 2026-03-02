#include <iostream>
#include <thread>
#include "./water.h"
#include "./config/waterConfig.h"
#include "jsonTools/read.h"
/**
 * Start point for water tank
 * @param argc 2
 * @param argv File (configuragion name), telemetry port, sync port
 *
 */
int main(int argc, char *argv[]) {
    //Check number of arguments
    if (argc < 3) return 1;
    //Loading configuration file

    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\fuel\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::WaterStructure>(path.c_str());

    //Ceate obj water tank
    auto tank = hardware::Water(std::move(res));
    //Initialize communivation modules
    tank.telemetryCommunication.startTransmittingTelemetry(argv[2]);
    tank.update.initUpdate(std::chrono::milliseconds(500));
    if (!tank.sync.initSynchronizer(argv[3]))return 1;

    std::cout << "Water tank menu : " << std::endl;
    std::cout << "1) Set level" << std::endl;
    std::cout << "2) Set flow" << std::endl;
    std::cout << "3) Set temperature" << std::endl;
    std::cout << "4) Start transmitting telemetry data" << std::endl;
    std::cout << "5) Stop transmitting telemetry data" << std::endl;
    tank.setState(100);
    while (true) {
        tank.sync.checkForMsg();
        std::cout << tank.cellCurrentDensity << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    //Program start point  update 1s; send 10s ~15ms code
    auto lastUpdate = std::chrono::steady_clock::now();
    auto lastTelemetry = std::chrono::steady_clock::now();

    auto now = std::chrono::steady_clock::now();
    auto durUpdate = std::chrono::steady_clock::now();

    //-500ms send, update controller(200ms), check hot line 50ms
    unsigned long long i = 0;
    /* while (true) {
         now = std::chrono::steady_clock::now();

         durUpdate = now - lastUpdate;
         // Updating obj
         if (durUpdate >= std::chrono::seconds(1)) {
             tank.updateObj();
             lastUpdate = now; // Reset timer
         }

         // Sending telemetry
         if (now - lastTelemetry >= std::chrono::seconds(10)) {
             tank.telemetryCommunication->send();
             lastTelemetry = now; // Reset timer
         }

         // Pause
         std::cout << i++ << std::endl;
         // std::this_thread::sleep_for(std::chrono::milliseconds(1));
     }
     // auto now = std::chrono::steady_clock::now();
     // auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - lastUpdate);
     // std::cout << duration.count() << "ms" << std::endl;*/
    return 0;
}
