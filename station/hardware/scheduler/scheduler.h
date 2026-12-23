#pragma once
#include <atomic>
#include <chrono>
#include <functional>
#include <vector>

namespace scheduler {
    struct Task {
        std::chrono::milliseconds interval;
        std::function<void()> callback;
        std::chrono::steady_clock::time_point lastRun;
    };

    /**
     * @brief Single-threaded loop running periodic tasks until SIGINT/SIGTERM.
     */
    class Scheduler {
    private:
        std::vector<Task> tasks;

        static std::atomic<bool> stopRequested;

        static void onSignal(int);

    public:
        Scheduler();

        void addTask(int intervalMs, std::function<void()> callback);

        /**
         * @brief Runs the tasks; returns once the process receives a stop signal.
         */
        void run();
    };
}
