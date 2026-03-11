#pragma once
#include <atomic>
#include <chrono>
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <thread>
#include <vector>

namespace scheduler {
    struct Task {
        std::string name;
        int intervalMs;
        std::function<void()> callback;
        std::chrono::steady_clock::time_point lastRun;
    };


    class Scheduler {
    private:
        std::vector<Task> tasks;
        std::vector<std::thread> blockingThreads;
        std::atomic<bool> running;

    public:
        Scheduler();

        ~Scheduler();

        void addTask(const std::string &name, int intervalMs, const std::function<void()> &cb);

        void run();
    };


#ifdef _WIN32
#include <conio.h>

    inline bool hasTerminalInput() {
        return _kbhit() != 0;
    }
#else
#include <sys/select.h>
#include <unistd.h>
    inline bool hasTerminalInput() {
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        timeval tv{0, 0};
        return select(1, &fds, nullptr, nullptr, &tv) > 0;
    }
#endif

    template<typename T>
    std::optional<T> tryRead() {
        if (!hasTerminalInput()) return std::nullopt;
        T value;
        if (std::cin >> value) return value; // read ok
        std::cin.clear(); // read failed (wrong type)
        std::cin.ignore();
        return std::nullopt;
    }

    inline std::optional<bool> tryConfirm() {
        if (!hasTerminalInput()) return std::nullopt;
        std::string s;
        if (std::cin >> s) return s == "Y";
        return std::nullopt;
    }

    template<typename T>
    void terinalFunction(T &tank, std::function<void()> printMenu, std::function<bool(T&, int, bool)> executeCommand) {
        static bool menuPrinted = false;
        static bool promptPrinted = false;
        static int num = -1;

        if (!menuPrinted) {
            printMenu();
            std::cout << "Choice: ";
            menuPrinted = true;
            return;
        }

        if (num == -1) {
            if (auto x = tryRead<int>()) {
                num = *x;
            }
            return;
        }

        // Have a command — execute it
        if (executeCommand(tank, num, !promptPrinted)) {
            // Done — reset everything
            menuPrinted = false;
            promptPrinted = false;
            num = -1;
        } else {
            promptPrinted = true; // prompt was printed, don't repeat it
        }
    }
}
