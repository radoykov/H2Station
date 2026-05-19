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


void core::EngineCore::controlCoolers() {
    for (const auto &c: cfg.coolers) {
    }
}

void core::EngineCore::controlStacks() {
    for (const auto &s: cfg.stacks) {

    }
}
