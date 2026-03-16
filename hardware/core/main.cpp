#include <iostream>
#include "./stack.h"
#include "./config/stackConfig.h"
#include "jsonTools/read.h"
#include "scheduler/scheduler.h"
#include "timer/timer.h"

void printMenu();

bool executeCommand(hardware::CellStack &stack, int number, bool printText);

/**
 * Start point for water stack
 * @param argc 2
 * @param argv File (configuragion name), command port, telemetry port, sync port
 */
int main(int argc, char *argv[]) {
    if (argc < 5) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\core\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::CellStackStructure>(path.c_str());
    //Create obj
    auto stack = hardware::CellStack(std::move(res));
    //Init communications
    // stack.commands.initCommandQ(argv[2]);
    stack.telemetry.startTransmittingTelemetry(argv[3]);
    if (!stack.sync.initSynchronizer(argv[4], stack.getActiveArea()))return 1;
    auto timer = timer::Timer();

    scheduler::Scheduler scheduler;
    scheduler.addTask("Sync", timer.data->sync, [&]() { stack.sync.checkForMsg(timer.data->simulation); });
    scheduler.addTask("Telemetry", timer.data->telemetry, [&]() { stack.telemetry.send(); });
    scheduler.addTask("Commands", timer.data->commands, [&]() { stack.commands.checkMsgs(); });
    scheduler.addTask("Terminal", timer.data->terminal, [&]() {
        scheduler::terinalFunction<hardware::CellStack>(stack, printMenu, executeCommand);
    });
    //Start
    scheduler.run();
}

void printMenu() {
    std::cout << "Stack menu : " << std::endl;
    std::cout << "1) Start transmitting telemetry data" << std::endl;
    std::cout << "2) Stop transmitting telemetry data" << std::endl;
    std::cout << "3) Start command communication" << std::endl;
    std::cout << "4) Stop command communication" << std::endl;
    std::cout << "5) Start synchronizer" << std::endl;
    std::cout << "6) Stop synchronizer" << std::endl;
    std::cout << "---------------------" << std::endl;
    std::cout << "7) Get voltage" << std::endl;
    std::cout << "8) Get current density" << std::endl;
    std::cout << "9) Get temperature" << std::endl;
    std::cout << "10) Get water tube pressure" << std::endl;
    std::cout << "11) Get cooler tube pressure" << std::endl;
    std::cout << "---------------------" << std::endl;
    std::cout << "12) Set voltage" << std::endl;
    std::cout << "13) Set current density" << std::endl;
    std::cout << "14) Set temperature" << std::endl;
    std::cout << "15) Set water tube pressure" << std::endl;
    std::cout << "16) Set cooler tube pressure" << std::endl;
}

bool executeCommand(hardware::CellStack &stack, int number, bool printText) {
    if (printText) {
        switch (number) {
            case 1: {
                std::cout << "New telemetry port: ";
                break;
            }
            case 2: {
                std::cout << "Stop transmitting telemetry data on port : " <<
                        (stack.telemetry.getCurrentPort() ? *stack.telemetry.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 3: {
                std::cout << "New command port: ";
                break;
            }
            case 4: {
                std::cout << "Stop command queue on port : " <<
                        (stack.commands.getCurrentPort() ? *stack.commands.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 5: {
                std::cout << "New synchronizer port: ";
                break;
            }
            case 6: {
                std::cout << "Stop synchronizer communication on port : " <<
                        (stack.sync.getCurrentPort() ? *stack.sync.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 7: {
                std::cout << "Current voltage: " << stack.getVoltage() << std::endl;
                break;
            }
            case 8: {
                std::cout << "Current: " << stack.getCurrentDensity() << std::endl;
                break;
            }
            case 9: {
                std::cout << "Current temperature: " << stack.getTemperature() << std::endl;
                break;
            }
            case 10: {
                std::cout << "Current water tube pressure: " << stack.getWaterTubePressure() << std::endl;
                break;
            }
            case 11: {
                std::cout << "Current cooler tube pressure: " << stack.getCoolerTubePressure() << std::endl;
                break;
            }
            case 12: {
                std::cout << "New voltage: ";
                break;
            }
            case 13: {
                std::cout << "New current: ";
                break;
            }
            case 14: {
                std::cout << "New temperature: ";
                break;
            }
            case 15: {
                std::cout << "New water tube pressure: ";
                break;
            }
            case 16: {
                std::cout << "New cooler tube pressure: ";
                break;
            }

            default:
                return true;
        }
    }

    switch (number) {
        case 1: {
            if (auto val = scheduler::tryRead<std::string>()) {
                stack.telemetry.startTransmittingTelemetry(*val);
                return true;
            }
            break;
        }

        case 2: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) stack.telemetry.stopTransmittingTelemetry();
                return true;
            }
            break;
        }

        case 3: {
            if (auto val = scheduler::tryRead<std::string>()) {
                stack.commands.initCommandQ(*val);
                return true;
            }
            break;
        }

        case 4: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) stack.commands.destroyCommandQ();
                return true;
            }
            break;
        }

        case 5: {
            if (auto val = scheduler::tryRead<std::string>()) {
                stack.sync.initSynchronizer(*val);
                return true;
            }
            break;
        }

        case 6: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) stack.sync.stopSynchronizer();
                return true;
            }
            break;
        }

        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            return true;

        case 12: {
            if (auto val = scheduler::tryRead<float>()) {
                stack.setVoltage(*val);
                return true;
            }
            break;
        }

        case 13: {
            if (auto val = scheduler::tryRead<float>()) {
                stack.setCurrentDensity(*val);
                return true;
            }
            break;
        }

        case 14: {
            if (auto val = scheduler::tryRead<float>()) {
                stack.setTemperature(*val);
                return true;
            }
            break;
        }
        case 15: {
            if (auto val = scheduler::tryRead<float>()) {
                stack.setWaterTubePressure(*val);
                return true;
            }
            break;
        }
        case 16: {
            if (auto val = scheduler::tryRead<float>()) {
                stack.setCoolerTubePressure(*val);
                return true;
            }
            break;
        }
        default:
            return true;
    }
    return false;
}
