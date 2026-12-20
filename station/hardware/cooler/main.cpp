#include <iostream>
#include "cooler.h"
#include "jsonTools/readConfig.h"
#include "module/moduleRunner.h"

/**
 * Cooler process.
 * Usage: cooler <config file> <command port> <telemetry port> <sync port>
 */
int main(int argc, char *argv[]) {
    const auto args = runtime::parseModuleArgs(argc, argv);
    if (!args) return 1;

    hardware::Cooler cooler(jsonTools::readConfig<hardwareConfig::CoolerStructure>(CONFIG_DIR + args->configFile));

    terminal::TerminalMenu menu("Cooler");
    runtime::addCommunicationEntries(menu, cooler);
    menu.addSeparator();
    menu.addInfo("Get flow (L/s)", [&cooler] { std::cout << "Current flow: " << cooler.getFlow() << std::endl; });
    menu.addInfo("Get temperature",
                 [&cooler] { std::cout << "Current temperature: " << cooler.getTemperature() << std::endl; });
    menu.addSeparator();
    menu.addInput<float>("Set flow", "New flow: ", [&cooler](float value) { cooler.setFlow(value); });
    menu.addInput<float>("Set temperature", "New temperature: ",
                         [&cooler](float value) { cooler.setTemperature(value); });

    return runtime::runModule(cooler, *args, menu);
}
