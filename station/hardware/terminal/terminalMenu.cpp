#include "terminalMenu.h"

namespace {
    constexpr auto kSeparatorLine = "---------------------";
}

terminal::TerminalMenu::TerminalMenu(std::string title) : title(std::move(title)) {
}

void terminal::TerminalMenu::addSeparator() {
    pendingSeparator = true;
}

void terminal::TerminalMenu::addInfo(std::string label, std::function<void()> print) {
    addEntry(std::move(label), std::move(print), [] { return true; });
}

void terminal::TerminalMenu::addConfirmation(std::string label, std::function<void()> describe,
                                             std::function<void()> action) {
    addEntry(std::move(label),
             [describe = std::move(describe)] {
                 describe();
                 std::cout << " (Y/n): ";
             },
             [action = std::move(action)] {
                 const auto confirmed = tryConfirm();
                 if (confirmed && *confirmed) action();
                 return confirmed.has_value();
             });
}

void terminal::TerminalMenu::addEntry(std::string label, std::function<void()> prompt,
                                      std::function<bool()> tryComplete) {
    entries.push_back({std::move(label), pendingSeparator, std::move(prompt), std::move(tryComplete)});
    pendingSeparator = false;
}

void terminal::TerminalMenu::poll() {
    if (!menuShown) {
        printMenu();
        std::cout << "Choice: ";
        menuShown = true;
        return;
    }

    if (!selected) {
        selected = tryRead<int>();
        return;
    }

    if (*selected < 1 || *selected > static_cast<int>(entries.size())) {
        reset();
        return;
    }

    const Entry &entry = entries[*selected - 1];
    if (!promptShown) {
        entry.prompt();
        promptShown = true;
    }
    if (entry.tryComplete()) {
        reset();
    }
}

void terminal::TerminalMenu::printMenu() const {
    std::cout << title << " menu : " << std::endl;
    for (std::size_t i = 0; i < entries.size(); ++i) {
        if (entries[i].separatorBefore) std::cout << kSeparatorLine << std::endl;
        std::cout << i + 1 << ") " << entries[i].label << std::endl;
    }
}

void terminal::TerminalMenu::reset() {
    menuShown = false;
    promptShown = false;
    selected.reset();
}
