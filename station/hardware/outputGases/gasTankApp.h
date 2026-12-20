#pragma once
#include <iomanip>
#include <iostream>
#include <string>
#include "gasTank.h"
#include "jsonTools/readConfig.h"
#include "module/moduleRunner.h"

namespace outputGases {
    /**
     * @brief Entry point shared by the hydrogen and oxygen tank processes.
     * Usage: <exe> <config file> <command port> <telemetry port> <sync port>
     */
    template<typename Traits>
    int runGasTankProcess(int argc, char *argv[], const std::string &configDir) {
        const auto args = runtime::parseModuleArgs(argc, argv);
        if (!args) return 1;

        hardware::GasTank<Traits> tank(
            jsonTools::readConfig<hardwareConfig::GasTankStructure>(configDir + args->configFile));

        terminal::TerminalMenu menu(Traits::displayName);
        runtime::addCommunicationEntries(menu, tank);
        menu.addSeparator();
        menu.addInfo("Get outer pressure", [&tank] {
            std::cout << "Current outer pressure: " << std::fixed << std::setprecision(6) << tank.getOuterPressure()
                      << std::endl;
        });
        menu.addInfo("Get inner pressure", [&tank] {
            std::cout << "Current inner pressure: " << std::fixed << std::setprecision(6) << tank.getInnerPressure()
                      << std::endl;
        });
        menu.addInfo("Get temperature",
                     [&tank] { std::cout << "Current temperature: " << tank.getTemperature() << std::endl; });
        menu.addInfo("Get valve position [0.0, 1.0]",
                     [&tank] { std::cout << "Current valve position: " << tank.getValve() << std::endl; });
        menu.addInfo("Get refueling flow",
                     [&tank] { std::cout << "Current refueling flow: " << tank.getRefuelingFlow() << std::endl; });
        menu.addSeparator();
        menu.addInput<double>("Set outer pressure", "New outer pressure: ",
                              [&tank](double value) { tank.setOuterPressure(value); });
        menu.addInput<double>("Set inner pressure", "New inner pressure: ",
                              [&tank](double value) { tank.setInnerPressure(value); });
        menu.addInput<float>("Set temperature", "New temperature: ",
                             [&tank](float value) { tank.setTemperature(value); });
        menu.addInput<float>("Set valve position", "New valve position: ",
                             [&tank](float value) { tank.setValve(value); });
        menu.addInput<float>("Set refueling flow", "New refueling flow: ",
                             [&tank](float value) { tank.setRefuelingFlow(value); });

        return runtime::runModule(tank, *args, menu);
    }
}
