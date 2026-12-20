#include <iostream>
#include "stack.h"
#include "jsonTools/readConfig.h"
#include "module/moduleRunner.h"

/**
 * Electrolysis stack process.
 * Usage: core <config file> <command port> <telemetry port> <sync port>
 */
int main(int argc, char *argv[]) {
    const auto args = runtime::parseModuleArgs(argc, argv);
    if (!args) return 1;

    hardware::CellStack stack(
        jsonTools::readConfig<hardwareConfig::CellStackStructure>(CONFIG_DIR + args->configFile));
    const auto activeArea = static_cast<float>(stack.getActiveArea());

    terminal::TerminalMenu menu("Stack");
    runtime::addCommunicationEntries(menu, stack, activeArea);
    menu.addSeparator();
    menu.addInfo("Get voltage", [&stack] { std::cout << "Current voltage: " << stack.getVoltage() << std::endl; });
    menu.addInfo("Get current density",
                 [&stack] { std::cout << "Current density: " << stack.getCurrentDensity() << std::endl; });
    menu.addInfo("Get temperature",
                 [&stack] { std::cout << "Current temperature: " << stack.getTemperature() << std::endl; });
    menu.addSeparator();
    menu.addInput<float>("Set voltage", "New voltage: ", [&stack](float value) { stack.setVoltage(value); });
    menu.addInput<float>("Set current density", "New current density: ",
                         [&stack](float value) { stack.setCurrentDensity(value); });
    menu.addInput<float>("Set temperature", "New temperature: ",
                         [&stack](float value) { stack.setTemperature(value); });

    return runtime::runModule(stack, *args, menu, activeArea);
}
