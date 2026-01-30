#pragma once
#include <memory>
#include "istack.h"
#include "config/stack/stack.h"
#include "core/stack.h"

namespace software {
    class Stack {
    private:
        std::unique_ptr<interface::ICellStack> stack;
        std::unique_ptr<softwareConfig::StackStructure> props;
        float maxPower;
        float workingTime;

    public:
        Stack();
        Stack(std::unique_ptr<softwareConfig::StackStructure> softwareConfig, std::unique_ptr<interface::ICellStack> stack);

    };
}
