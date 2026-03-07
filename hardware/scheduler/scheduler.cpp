#include "scheduler.h"

scheduler::Scheduler::Scheduler() : running(true) {
}

scheduler::Scheduler::~Scheduler() {
    // Signal and join all blocking threads on destruction
    running = false;
    for (auto &t: blockingThreads) {
        if (t.joinable()) t.join();
    }
}

void scheduler::Scheduler::addTask(const std::string &name, int intervalMs, const std::function<void()> &cb) {
    tasks.push_back({name, intervalMs, cb, std::chrono::steady_clock::now()});
}

// Blocking tasks get their own thread automatically
void scheduler::Scheduler::addBlockingTask(std::string name, std::function<void()> cb) {
    blockingThreads.emplace_back([this, cb]() {
        while (running) {
            cb();
        }
    });
}

void scheduler::Scheduler::run() {
    while (true) {
        auto now = std::chrono::steady_clock::now();
        auto nextWakeUp = now + std::chrono::milliseconds(1000);

        for (auto &task: tasks) {
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - task.lastRun).count();
            if (elapsed >= task.intervalMs) {
                task.callback();
                task.lastRun = now;
            }

            auto nextRun = task.lastRun + std::chrono::milliseconds(task.intervalMs);
            if (nextRun < nextWakeUp) {
                nextWakeUp = nextRun;
            }
        }

        std::this_thread::sleep_until(nextWakeUp);
    }
}
