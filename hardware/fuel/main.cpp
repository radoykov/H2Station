#include <iostream>
#include <thread>
#include "./water.h"
#include "./config/waterConfig.h"
#include "jsonTools/read.h"
#include "scheduler/scheduler.h"
#include "timer/timer.h"

void printMenu();

bool executeCommand(hardware::Water &tank, int number, bool printText);

/**
 * Start point for water tank
 * @param argc 2
 * @param argv File obj config,command port, telemetry port, sync port
 *
 */
int main(int argc, char *argv[]) {
    //Check number of arguments
    if (argc < 5) return 1;
    //Loading configuration file for the obj
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\fuel\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::WaterStructure>(path.c_str());

    //Ceate obj water tank
    auto tank = hardware::Water(std::move(res));

    //Initialize communivation modules
    // tank.commands.initCommandQ(argv[2]);
    tank.telemetry.startTransmittingTelemetry(argv[3]);
    if (!tank.sync.initSynchronizer(argv[4]))return 1;
    auto timer = timer::Timer();

    scheduler::Scheduler scheduler;
    scheduler.addTask("Sync", timer.data->sync, [&]() { tank.sync.checkForMsg(timer.data->simulation); });
    scheduler.addTask("Telemetry", timer.data->telemetry, [&]() { tank.telemetry.send(); });
    scheduler.addTask("Commands", timer.data->commands, [&]() { tank.commands.checkMsgs(); });
    scheduler.addTask("Terminal", timer.data->terminal, [&]() {
        scheduler::terinalFunction<hardware::Water>(tank, printMenu, executeCommand);
    });
    //Start
    scheduler.run();
    return 0;
}

void printMenu() {
    std::cout << "Water tank menu : " << std::endl;
    std::cout << "1) Start transmitting telemetry data" << std::endl;
    std::cout << "2) Stop transmitting telemetry data" << std::endl;
    std::cout << "3) Start command communication" << std::endl;
    std::cout << "4) Stop command communication" << std::endl;
    std::cout << "5) Start synchronizer" << std::endl;
    std::cout << "6) Stop synchronizer" << std::endl;
    std::cout << "---------------------" << std::endl;
    std::cout << "7) Get level" << std::endl;
    std::cout << "8) Get flow (mL/s)" << std::endl;
    std::cout << "9) Get temperature" << std::endl;
    std::cout << "10) Get pressure" << std::endl;
    std::cout << "---------------------" << std::endl;
    std::cout << "11) Set level" << std::endl;
    std::cout << "12) Set flow" << std::endl;
    std::cout << "13) Set temperature" << std::endl;
    std::cout << "14) Set pressure" << std::endl;
}

bool executeCommand(hardware::Water &tank, int number, bool printText) {
    if (printText) {
        switch (number) {
            case 1: {
                std::cout << "New telemetry port: ";
                break;
            }
            case 2: {
                std::cout << "Stop transmitting telemetry data on port : " <<
                        (tank.telemetry.getCurrentPort() ? *tank.telemetry.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 3: {
                std::cout << "New command port: ";
                break;
            }
            case 4: {
                std::cout << "Stop command queue on port : " <<
                        (tank.commands.getCurrentPort() ? *tank.commands.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 5: {
                std::cout << "New synchronizer port: ";
                break;
            }
            case 6: {
                std::cout << "Stop synchronizer communication on port : " <<
                        (tank.sync.getCurrentPort() ? *tank.sync.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 7: {
                std::cout << "Current level: " << tank.getLevel() << std::endl;
                break;
            }
            case 8: {
                std::cout << "Current flow: " << tank.getFlow() << std::endl;
                break;
            }
            case 9: {
                std::cout << "Current temperature: " << tank.getTemperature() << std::endl;
                break;
            }
            case 10: {
                std::cout << "Current pressure: " << tank.getPressure() << std::endl;
                break;
            }
            case 11: {
                std::cout << "New level: ";
                break;
            }
            case 12: {
                std::cout << "New flow: ";
                break;
            }
            case 13: {
                std::cout << "New temperature: ";
                break;
            }
            case 14: {
                std::cout << "New pressure: ";
                break;
            }
            default:
                return true;
        }
    }

    switch (number) {
        case 1: {
            if (auto val = scheduler::tryRead<std::string>()) {
                tank.telemetry.startTransmittingTelemetry(*val);
                return true;
            }
            break;
        }

        case 2: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) tank.telemetry.stopTransmittingTelemetry();
                return true;
            }
            break;
        }

        case 3: {
            if (auto val = scheduler::tryRead<std::string>()) {
                tank.commands.initCommandQ(*val);
                return true;
            }
            break;
        }

        case 4: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) tank.commands.destroyCommandQ();
                return true;
            }
            break;
        }

        case 5: {
            if (auto val = scheduler::tryRead<std::string>()) {
                tank.sync.initSynchronizer(*val);
                return true;
            }
            break;
        }

        case 6: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) tank.sync.stopSynchronizer();
                return true;
            }
            break;
        }
        //Getters
        case 7:
        case 8:
        case 9:
        case 10:
            return true;

        case 11: {
            if (auto val = scheduler::tryRead<float>()) {
                tank.setLevel(*val);
                return true;
            }
            break;
        }
        case 12: {
            if (auto val = scheduler::tryRead<float>()) {
                tank.setFlow(*val);
                return true;
            }
            break;
        }

        case 13: {
            if (auto val = scheduler::tryRead<float>()) {
                tank.setTemperature(*val);
                return true;
            }
            break;
        }
        case 14: {
            if (auto val = scheduler::tryRead<float>()) {
                tank.setPressure(*val);
                return true;
            }
            break;
        }

        default:
            return true;
    }
    return false;
}
