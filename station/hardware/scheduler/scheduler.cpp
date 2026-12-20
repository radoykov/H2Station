#include "scheduler.h"
#include <algorithm>
#include <csignal>
#include <thread>

namespace {
    // Upper bound on how long the loop sleeps, so a stop signal is noticed promptly
    constexpr std::chrono::milliseconds kMaxIdle{1000};
}

std::atomic<bool> scheduler::Scheduler::stopRequested{false};

scheduler::Scheduler::Scheduler() {
    std::signal(SIGTERM, onSignal);
    std::signal(SIGINT, onSignal);
}

void scheduler::Scheduler::onSignal(int) {
    stopRequested = true;
}

void scheduler::Scheduler::addTask(const std::string &name, int intervalMs, std::function<void()> callback) {
    tasks.push_back({name, std::chrono::milliseconds(intervalMs), std::move(callback), std::chrono::steady_clock::now()});
}

void scheduler::Scheduler::run() {
    while (!stopRequested) {
        const auto now = std::chrono::steady_clock::now();
        auto nextWakeUp = now + kMaxIdle;

        for (auto &task: tasks) {
            if (now - task.lastRun >= task.interval) {
                task.callback();
                task.lastRun = now;
            }
            nextWakeUp = std::min(nextWakeUp, task.lastRun + task.interval);
        }

        std::this_thread::sleep_until(nextWakeUp);
    }
}
