#include "update.h"

simulation::UpdateObj::UpdateObj() {
}

simulation::UpdateObj::~UpdateObj() {
    stopSim();
}

void simulation::UpdateObj::startSim(std::chrono::seconds interval) {
    if (running || interval <= std::chrono::seconds(0)) return;
    running = true;
    this->interval = interval;

    // Start while on new thread
    worker = std::thread([this, interval]() {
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
