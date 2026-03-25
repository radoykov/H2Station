#include <iomanip>
#include "iostream"
#include "o2.h"
#include "../../jsonTools/read.h"
#include "../../scheduler/scheduler.h"
#include "./config/OxygenStructure.h"

void printMenu();

bool executeCommand(hardware::OxygenTank &o2Tank, int number, bool printText);

/**
 * Start point for water o2Tank
 * @param argc 2
 * @param argv File obj config,command port, telemetry port, sync port
 */
int main(int argc, char *argv[]) {
    if (argc < 5) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\outputGases\\o2\\config\\" +
                       std::string(argv[1]);
    auto res = read<hardwareConfig::OxygenStructure>(path.c_str());
    auto o2Tank = hardware::OxygenTank(std::move(res));


    //Initialize communivation modules
    // o2Tank.commands.initCommandQ(argv[2]);
    o2Tank.telemetry.startTransmittingTelemetry(argv[3]);
    if (!o2Tank.sync.initSynchronizer(argv[4]))return 1;
    auto timer = timer::Timer();

    scheduler::Scheduler scheduler;
    scheduler.addTask("Sync", timer.data->sync, [&]() { o2Tank.sync.checkForMsg(timer.data->simulation); });
    scheduler.addTask("Telemetry", timer.data->telemetry, [&]() { o2Tank.telemetry.send(); });
    scheduler.addTask("Commands", timer.data->commands, [&]() { o2Tank.commands.checkMsgs(); });
    scheduler.addTask("Terminal", timer.data->terminal, [&]() {
        scheduler::terinalFunction<hardware::OxygenTank>(o2Tank, printMenu, executeCommand);
    });
    //Start
    scheduler.run();
}

void printMenu() {
    std::cout << "Oxygen tank menu : " << std::endl;
    std::cout << "1) Start transmitting telemetry data" << std::endl;
    std::cout << "2) Stop transmitting telemetry data" << std::endl;
    std::cout << "3) Start command communication" << std::endl;
    std::cout << "4) Stop command communication" << std::endl;
    std::cout << "5) Start synchronizer" << std::endl;
    std::cout << "6) Stop synchronizer" << std::endl;
    std::cout << "---------------------" << std::endl;
    std::cout << "7) Get outer pressure" << std::endl;
    std::cout << "8) Get inner pressure" << std::endl;
    std::cout << "9) Get temperature" << std::endl;
    std::cout << "10) Get valve position [0.0, 1.0] " << std::endl;
    std::cout << "11) Get refueling flow" << std::endl;
    std::cout << "---------------------" << std::endl;
    std::cout << "12) Set outer pressure" << std::endl;
    std::cout << "13) Set inner pressure" << std::endl;
    std::cout << "14) Set temperature" << std::endl;
    std::cout << "15) Set valve position" << std::endl;
    std::cout << "16) Set refueling flow" << std::endl;
}

bool executeCommand(hardware::OxygenTank &o2Tank, int number, bool printText) {
    if (printText) {
        switch (number) {
            case 1: {
                std::cout << "New telemetry port: ";
                break;
            }
            case 2: {
                std::cout << "Stop transmitting telemetry data on port : " <<
                        (o2Tank.telemetry.getCurrentPort() ? *o2Tank.telemetry.getCurrentPort() : "no port") <<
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
                        (o2Tank.commands.getCurrentPort() ? *o2Tank.commands.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 5: {
                std::cout << "New synchronizer port: ";
                break;
            }
            case 6: {
                std::cout << "Stop synchronizer communication on port : " <<
                        (o2Tank.sync.getCurrentPort() ? *o2Tank.sync.getCurrentPort() : "no port") << std::endl;
                std::cout << " (Y/n): ";
                break;
            }
            case 7: {
                std::cout << "Current outer pressure: " << std::fixed << std::setprecision(6) << o2Tank.
                        getOuterPressure() << std::endl;
                break;
            }
            case 8: {
                std::cout << "Current innner pressure: " << std::fixed << std::setprecision(6) << o2Tank.
                        getInnerPressure() << std::endl;
                break;
            }
            case 9: {
                std::cout << "Current temperature: " << o2Tank.getTemperature() << std::endl;
                break;
            }
            case 10: {
                std::cout << "Current valve position: " << o2Tank.getValve() << std::endl;
                break;
            }
            case 11: {
                std::cout << "Current refueling flow: " << o2Tank.getRefuelingFlow() << std::endl;
                break;
            }
            case 12: {
                std::cout << "Current outer pressure: ";
                break;
            }
            case 13: {
                std::cout << "Current inner pressure: ";
                break;
            }
            case 14: {
                std::cout << "New temperature: ";
                break;
            }
            case 15: {
                std::cout << "New valve position: ";
                break;
            }
            case 16: {
                std::cout << "New refueling flow: ";
                break;
            }
            default:
                return true;
        }
    }

    switch (number) {
        case 1: {
            if (auto val = scheduler::tryRead<std::string>()) {
                o2Tank.telemetry.startTransmittingTelemetry(*val);
                return true;
            }
            break;
        }

        case 2: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) o2Tank.telemetry.stopTransmittingTelemetry();
                return true;
            }
            break;
        }

        case 3: {
            if (auto val = scheduler::tryRead<std::string>()) {
                o2Tank.commands.initCommandQ(*val);
                return true;
            }
            break;
        }

        case 4: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) o2Tank.commands.destroyCommandQ();
                return true;
            }
            break;
        }

        case 5: {
            if (auto val = scheduler::tryRead<std::string>()) {
                o2Tank.sync.initSynchronizer(*val);
                return true;
            }
            break;
        }

        case 6: {
            if (auto ok = scheduler::tryConfirm()) {
                if (*ok) o2Tank.sync.stopSynchronizer();
                return true;
            }
            break;
        }
        //Getters
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            return true;

        case 12: {
            if (auto val = scheduler::tryRead<double>()) {
                o2Tank.setOuterPressure(*val);
                return true;
            }
            break;
        }
        case 13: {
            if (auto val = scheduler::tryRead<double>()) {
                o2Tank.setInnerPressure(*val);
                return true;
            }
            break;
        }

        case 14: {
            if (auto val = scheduler::tryRead<float>()) {
                o2Tank.setTemperature(*val);
                return true;
            }
            break;
        }
        case 15: {
            if (auto val = scheduler::tryRead<float>()) {
                o2Tank.setValve(*val);
                return true;
            }
            break;
        }
        case 16: {
            if (auto val = scheduler::tryRead<float>()) {
                o2Tank.setRefuelingFlow(*val);
                return true;
            }
            break;
        }

        default:
            return true;
    }
    return false;
}
