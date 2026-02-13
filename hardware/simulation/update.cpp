#include "update.h"

simulation::UpdateObj::UpdateObj() : interval(std::chrono::seconds(0)) {
}

simulation::UpdateObj::~UpdateObj() {
    stopSim();
}

void simulation::UpdateObj::startSim(std::chrono::seconds time) {
    if (running || time <= std::chrono::seconds(0)) return;
    running = true;
    this->interval = time;

    // Start while on new thread
    worker = std::thread([this, time]() {
        while (running) {
            update();
            std::this_thread::sleep_for(interval);
        }
    });
}

void simulation::UpdateObj::stopSim() {
    running = false;
    if (worker.joinable()) {
        worker.join(); // Wait thread to finish
    }
}

std::chrono::seconds simulation::UpdateObj::getTimeInterval() {
    return this->interval;
}
