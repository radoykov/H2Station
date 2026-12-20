#pragma once
#include <iostream>
#include <limits>
#include <optional>
#include <string>

namespace terminal {
    /**
     * @brief Returns true when the user has typed something, without blocking.
     */
    bool hasInput();

    /**
     * @brief Reads one value if input is waiting; never blocks the scheduler.
     * @return the value, or nothing when there is no input or it has the wrong type
     */
    template<typename T>
    std::optional<T> tryRead() {
        if (!hasInput()) return std::nullopt;

        T value;
        if (std::cin >> value) return value;

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    /**
     * @brief Reads a Y/n answer if input is waiting. Only "Y" confirms.
     */
    inline std::optional<bool> tryConfirm() {
        if (auto answer = tryRead<std::string>()) return *answer == "Y";
        return std::nullopt;
    }
}
