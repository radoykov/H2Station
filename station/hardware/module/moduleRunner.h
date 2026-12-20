#pragma once
#include <iostream>
#include <optional>
#include <string>
#include "scheduler/scheduler.h"
#include "terminal/terminalMenu.h"
#include "timer/timer.h"

namespace runtime {
    /**
     * @brief Command line of every hardware process: <config file> <command port> <telemetry port> <sync port>
     */
    struct ModuleArgs {
        std::string configFile;
        std::string commandPort;
        std::string telemetryPort;
        std::string syncPort;
    };

    inline std::optional<ModuleArgs> parseModuleArgs(int argc, char *argv[]) {
        if (argc < 5) {
            std::cerr << "Usage: " << argv[0] << " <config file> <command port> <telemetry port> <sync port>"
                      << std::endl;
            return std::nullopt;
        }
        return ModuleArgs{argv[1], argv[2], argv[3], argv[4]};
    }

    inline std::string portLabel(const std::optional<std::string> &port) {
        return port ? *port : "no port";
    }

    /**
     * @brief Adds menu entries 1-6, which start and stop the module's three message queues.
     * @param cellActiveArea Sent in the controller handshake when the synchronizer restarts (stacks only)
     */
    template<typename Module>
    void addCommunicationEntries(terminal::TerminalMenu &menu, Module &module, float cellActiveArea = 0.0f) {
        menu.addInput<std::string>("Start transmitting telemetry data", "New telemetry port: ",
                                   [&module](const std::string &port) {
                                       module.telemetry.startTransmittingTelemetry(port);
                                   });
        menu.addConfirmation("Stop transmitting telemetry data",
                             [&module] {
                                 std::cout << "Stop transmitting telemetry data on port : "
                                           << portLabel(module.telemetry.getCurrentPort()) << std::endl;
                             },
                             [&module] { module.telemetry.stopTransmittingTelemetry(); });

        menu.addInput<std::string>("Start command communication", "New command port: ",
                                   [&module](const std::string &port) { module.commands.initCommandQ(port); });
        menu.addConfirmation("Stop command communication",
                             [&module] {
                                 std::cout << "Stop command queue on port : "
                                           << portLabel(module.commands.getCurrentPort()) << std::endl;
                             },
                             [&module] { module.commands.destroyCommandQ(); });

        menu.addInput<std::string>("Start synchronizer", "New synchronizer port: ",
                                   [&module, cellActiveArea](const std::string &port) {
                                       module.sync.initSynchronizer(port, cellActiveArea);
                                   });
        menu.addConfirmation("Stop synchronizer",
                             [&module] {
                                 std::cout << "Stop synchronizer communication on port : "
                                           << portLabel(module.sync.getCurrentPort()) << std::endl;
                             },
                             [&module] { module.sync.stopSynchronizer(); });
    }

    /**
     * @brief Connects the module to the engine and controller and runs it until a stop signal.
     * @return process exit code
     */
    template<typename Module>
    int runModule(Module &module, const ModuleArgs &args, terminal::TerminalMenu &menu,
                  float cellActiveArea = 0.0f) {
        module.commands.initCommandQ(args.commandPort);
        module.telemetry.startTransmittingTelemetry(args.telemetryPort);
        if (!module.sync.initSynchronizer(args.syncPort, cellActiveArea)) {
            std::cerr << "Controller did not acknowledge the handshake on port " << args.syncPort << std::endl;
            return 1;
        }

        const timer::Timer timer;
        const auto &timing = *timer.data;
        const auto simulationStepMs = static_cast<int>(timing.simulation);

        scheduler::Scheduler scheduler;
        scheduler.addTask("Sync", static_cast<int>(timing.sync),
                          [&module, simulationStepMs] { module.sync.checkForMsg(simulationStepMs); });
        scheduler.addTask("Telemetry", static_cast<int>(timing.telemetry), [&module] { module.telemetry.send(); });
        scheduler.addTask("Commands", static_cast<int>(timing.commands), [&module] { module.commands.checkMsgs(); });
        scheduler.addTask("Terminal", static_cast<int>(timing.terminal), [&menu] { menu.poll(); });
        scheduler.run();
        return 0;
    }
}
