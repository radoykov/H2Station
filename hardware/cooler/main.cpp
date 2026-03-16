#include "./cooler.h"
#include "iostream"
#include "./config/CoolerStructure.h"
#include "jsonTools/read.h"
#include "scheduler/scheduler.h"
#include "timer/timer.h"

void printMenu();

bool executeCommand(hardware::Cooler &cooler, int number, bool printText);

/**
 * Start point for water cooler
 * @param argc 2
 * @param argv File (configuragion name), command port, telemetry port, sync port
 */
int main(int argc, char *argv[]) {
    if (argc < 5) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\cooler\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::CoolerStructure>(path.c_str());
    //Create obj
    auto cooler = hardware::Cooler(std::move(res));
    //Init communications
    // cooler.commands.initCommandQ(argv[2]);
    cooler.telemetry.startTransmittingTelemetry(argv[3]);
    if (!cooler.sync.initSynchronizer(argv[4]))return 1;
    auto timer = timer::Timer();

    scheduler::Scheduler scheduler;
    scheduler.addTask("Sync", timer.data->sync, [&]() { cooler.sync.checkForMsg(timer.data->simulation); });
    scheduler.addTask("Telemetry", timer.data->telemetry, [&]() { cooler.telemetry.send(); });
    scheduler.addTask("Commands", timer.data->commands, [&]() { cooler.commands.checkMsgs(); });
    scheduler.addTask("Terminal", timer.data->terminal, [&]() {
        scheduler::terinalFunction<hardware::Cooler>(cooler, printMenu, executeCommand);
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
    std::cout << "7) Get flow (mL/s)" << std::endl;
    std::cout << "8) Get temperature" << std::endl;
    std::cout << "9) Get pressure" << std::endl;
    std::cout << "---------------------" << std::endl;
    std::cout << "10) Set flow" << std::endl;
    std::cout << "11) Set temperature" << std::endl;
    std::cout << "11) Set pressure" << std::endl;
}

bool executeCommand(hardware::Cooler &cooler, int number, bool printText) {
    if (printText) {
        switch (number) {
            case 1: {
                std::cout << "New telemetry port: ";
                break;
            }
            case 2: {
                std::cout << "Stop transmitting telemetry data on port : " <<
                        (cooler.telemetry.getCurrentPort() ? *cooler.telemetry.getCurrentPort() : "no port") <<
                        std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 3: {
                std::cout << "New command port: ";
                break;
            }
            case 4: {
                std::cout << "Stop command queue on port : " <<
                        (cooler.commands.getCurrentPort() ? *cooler.commands.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 5: {
                std::cout << "New synchronizer port: ";
                break;
            }
            case 6: {
                std::cout << "Stop synchronizer communication on port : " <<
                        (cooler.sync.getCurrentPort() ? *cooler.sync.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 7: {
                std::cout << "Current flow: " << cooler.getFlow() << std::endl;
                break;
            }
            case 8: {
                std::cout << "Current temperature: " << cooler.getTemperature() << std::endl;
                break;
            }
            case 9: {
                std::cout << "Current pressure: " << cooler.getPressure() << std::endl;
                break;
            }
            case 10: {
                std::cout << "New flow: ";
                break;
            }
            case 11: {
                std::cout << "New temperature: ";
                break;
            }
            case 12: {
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
                cooler.telemetry.startTransmittingTelemetry(*val);
                return true;
            }
            break;
        }

        case 2: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) cooler.telemetry.stopTransmittingTelemetry();
                return true;
            }
            break;
        }

        case 3: {
            if (auto val = scheduler::tryRead<std::string>()) {
                cooler.commands.initCommandQ(*val);
                return true;
            }
            break;
        }

        case 4: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) cooler.commands.destroyCommandQ();
                return true;
            }
            break;
        }

        case 5: {
            if (auto val = scheduler::tryRead<std::string>()) {
                cooler.sync.initSynchronizer(*val);
                return true;
            }
            break;
        }

        case 6: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) cooler.sync.stopSynchronizer();
                return true;
            }
            break;
        }

        case 7:
        case 8:
        case 9:
            return true;

        case 10: {
            if (auto val = scheduler::tryRead<float>()) {
                cooler.setFlow(*val);
                return true;
            }
            break;
        }

        case 11: {
            if (auto val = scheduler::tryRead<float>()) {
                cooler.setTemperature(*val);
                return true;
            }
            break;
        }
        case 12: {
            if (auto val = scheduler::tryRead<float>()) {
                cooler.setPressure(*val);
                return true;
            }
            break;
        }
        default:
            return true;
    }
    return false;
}
