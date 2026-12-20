#pragma once
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "terminal/terminalInput.h"

namespace terminal {
    /**
     * @brief Numbered, non-blocking console menu for a hardware process.
     *
     * The scheduler calls poll() periodically; each call does at most one step
     * (print the menu, read a choice, print a prompt, read the answer), so the
     * simulation keeps running while the user types.
     */
    class TerminalMenu {
    private:
        struct Entry {
            std::string label;
            bool separatorBefore;
            std::function<void()> prompt;
            // Returns true once the entry has everything it needs
            std::function<bool()> tryComplete;
        };

        std::string title;
        std::vector<Entry> entries;
        bool pendingSeparator = false;

        bool menuShown = false;
        bool promptShown = false;
        std::optional<int> selected;

        void addEntry(std::string label, std::function<void()> prompt, std::function<bool()> tryComplete);

        void printMenu() const;

        void reset();

    public:
        explicit TerminalMenu(std::string title);

        /** @brief Prints a separator line before the next entry. */
        void addSeparator();

        /** @brief Entry that prints something and finishes immediately. */
        void addInfo(std::string label, std::function<void()> print);

        /** @brief Entry that asks for a value of type T and passes it to apply. */
        template<typename T>
        void addInput(std::string label, std::string prompt, std::function<void(const T &)> apply) {
            addEntry(std::move(label),
                     [prompt = std::move(prompt)] { std::cout << prompt; },
                     [apply = std::move(apply)] {
                         auto value = tryRead<T>();
                         if (value) apply(*value);
                         return value.has_value();
                     });
        }

        /** @brief Entry that asks for Y/n and runs action only on "Y". */
        void addConfirmation(std::string label, std::function<void()> describe, std::function<void()> action);

        /** @brief Performs the next step of the menu dialog. */
        void poll();
    };
}
