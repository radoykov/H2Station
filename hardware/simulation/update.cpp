#include "update.h"

#include <algorithm>
simulation::UpdateService::UpdateService(std::chrono::milliseconds interval)
    : interval(interval), running(true),
      worker(&UpdateService::run, this) {
}

simulation::UpdateService::~UpdateService() {
    running = false;
    if (worker.joinable())
        worker.join();
}

void simulation::UpdateService::run() {
    while (running) {
        std::lock_guard lock(mtx);
        for (auto &obj: objects) {
            obj->update();
        }
        std::this_thread::sleep_for(interval);
    }
}

void simulation::UpdateService::registerObject(const std::shared_ptr<IUpdatable> &obj) {
    std::lock_guard lock(mtx);
    objects.push_back(obj);
}

void simulation::UpdateService::removeObject(const std::shared_ptr<IUpdatable> &obj) {
    std::lock_guard lock(mtx);
    objects.erase(std::remove(objects.begin(), objects.end(), obj), objects.end());
}
