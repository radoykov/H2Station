#pragma once
#include <memory>
#include "config/stack/stack.h"
#include "config/stack/structure.h"

struct Composed {
    std::unique_ptr<hardwareConfig::CellStackStructure> hConfig;
    std::unique_ptr<softwareConfig::StackStructure> sConfig;

    Composed(std::unique_ptr<hardwareConfig::CellStackStructure> h,
             std::unique_ptr<softwareConfig::StackStructure> s)
        : hConfig(std::move(h)), sConfig(std::move(s)) {}

    // Required movable
    Composed(Composed&&) = default;
    Composed& operator=(Composed&&) = default;

    // Optional (but usually deleted)
    Composed(const Composed&) = delete;
    Composed& operator=(const Composed&) = delete;
};
