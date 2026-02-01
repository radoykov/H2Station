#pragma once
#include <memory>
#include "stack.h"
#include "water.h"

//Need for passing data
namespace hardwareConfig {
    struct United {
        std::unique_ptr<CellStackStructure> stack;
        std::unique_ptr<WaterStructure> water;

        United(std::unique_ptr<CellStackStructure> stack, std::unique_ptr<WaterStructure> water)
            : stack(std::move(stack)), water(std::move(water)) {
        }
    };
}
