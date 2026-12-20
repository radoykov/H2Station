#include <iostream>
#include "water.h"
#include "jsonTools/readConfig.h"
#include "module/moduleRunner.h"

/**
 * Water tank process.
 * Usage: fuel <config file> <command port> <telemetry port> <sync port>
 */
int main(int argc, char *argv[]) {
    const auto args = runtime::parseModuleArgs(argc, argv);
    if (!args) return 1;

    hardware::Water tank(jsonTools::readConfig<hardwareConfig::WaterStructure>(CONFIG_DIR + args->configFile));

    terminal::TerminalMenu menu("Water tank");
    runtime::addCommunicationEntries(menu, tank);
    menu.addSeparator();
    menu.addInfo("Get level", [&tank] { std::cout << "Current level: " << tank.getLevel() << std::endl; });
    menu.addInfo("Get flow (mL/s)", [&tank] { std::cout << "Current flow: " << tank.getFlow() << std::endl; });
    menu.addInfo("Get temperature",
                 [&tank] { std::cout << "Current temperature: " << tank.getTemperature() << std::endl; });
    menu.addInfo("Get pressure", [&tank] { std::cout << "Current pressure: " << tank.getPressure() << std::endl; });
    menu.addSeparator();
    menu.addInput<float>("Set level", "New level: ", [&tank](float value) { tank.setLevel(value); });
    menu.addInput<float>("Set flow", "New flow: ", [&tank](float value) { tank.setFlow(value); });
    menu.addInput<float>("Set temperature", "New temperature: ", [&tank](float value) { tank.setTemperature(value); });
    menu.addInput<float>("Set pressure", "New pressure: ", [&tank](float value) { tank.setPressure(value); });

    return runtime::runModule(tank, *args, menu);
}
