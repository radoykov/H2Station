#include "SafetyMonitor.h"
#include <iostream>
#include <thread>
#include <chrono>

core::SafetyMonitor::SafetyMonitor(const software::Station &s) : station(s) {
}

void core::SafetyMonitor::run() {
    while (!stopRequested) {
        checkStacks();
        checkWaterTanks();
        checkCoolers();
        checkH2Tanks();
        checkO2Tanks();
        //Period of checks
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void core::SafetyMonitor::requestStop() { stopRequested = true; }

void core::SafetyMonitor::checkStacks() {
    //!! different submodule advance monitoring
    for (const auto &stack: station.getStacks()) {
        if (!stack->isTemperatureSafe()) {
            stack->setCurrentDensity(0);
        }
        if (!stack->isCurrentDensitySafe()) {
            stack->setCurrentDensity(0);
        }
        if (!stack->isVoltageSafe()) {
            stack->setCurrentDensity(0);
        }
    }
}

void core::SafetyMonitor::checkWaterTanks() {
    for (const auto &water: station.getWaterTanks()) {
        if (!water->isLevelSafe()) {
            water->setWaterFlow(0);
        }
        if (!water->isTemperatureSafe()) {
            water->setWaterFlow(0);
        }
        if (!water->isPressureSafe()) {
            water->setWaterFlow(0);
        }
    }
}

void core::SafetyMonitor::checkCoolers() {
    for (const auto &cooler: station.getCoolers()) {
        if (!cooler->isTemperatureSafe()) {
            cooler->setFluidFlow(0);
        }
    }
}

void core::SafetyMonitor::checkH2Tanks() {
    for (const auto &hyd: station.getH2Tanks()) {
        if (!hyd->isOuterPressureSafe()) {
            hyd->setValve(0.0);
        }
        if (!hyd->isInnerPressureSafe()) {
            hyd->setValve(0.0);
        }
        if (!hyd->isTemperatureSafe()) {
            hyd->setValve(0.0);
        }
    }
}

void core::SafetyMonitor::checkO2Tanks() {
    for (const auto &oxy: station.getO2Tanks()) {
        if (!oxy->isOuterPressureSafe()) {
            oxy->setValve(0.0);
        }
        if (!oxy->isInnerPressureSafe()) {
            oxy->setValve(0.0);
        }
        if (!oxy->isTemperatureSafe()) {
            oxy->setValve(0.0);
        }
    }
}
