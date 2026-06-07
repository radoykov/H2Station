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
    }
}

void core::SafetyMonitor::checkWaterTanks() {
    for (const auto &water: station.getTanks()) {
    }
}

void core::SafetyMonitor::checkCoolers() {
    for (const auto &cooler: station.getCoolers()) {
    }
}

void core::SafetyMonitor::checkH2Tanks() {
    for (const auto &h2: station.getH2Tanks()) {
    }
}

void core::SafetyMonitor::checkO2Tanks() {
    for (const auto &o2: station.getO2Tanks()) {
    }
}
