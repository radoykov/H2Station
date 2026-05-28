#include "engineCore.h"
#include <thread>
#include <chrono>
#include "commands.pb.h"

core::EngineCore::EngineCore(std::unique_ptr<software::Station> station) : station(std::move(station)) {
}

void core::EngineCore::run() {
    while (!stopRequested) {
        controlCoolers();
        controlStacks();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void core::EngineCore::requestStop() { stopRequested = true; }


void core::EngineCore::controlStacks() {
    for (const auto &stack: station->getStacks()) {
    }
}

void core::EngineCore::controlWaterTanks() {
    for (const auto &water: station->getWaterTanks()) {
    }
}

void core::EngineCore::controlCoolers() {
    for (const auto &cooler: station->getCoolers()) {
    }
}

void core::EngineCore::controlH2Tanks() {
    for (const auto &hyd: station->getH2Tanks()) {
    }
}

void core::EngineCore::controlO2Tanks() {
    for (const auto &oxy: station->getO2Tanks()) {
    }
}
