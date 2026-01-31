#pragma once
#include <memory>
#include "istack.h"
#include "config/initial/stack.h"
#include "core/stack.h"

namespace software {
    class Stack {
    private:
        std::unique_ptr<interface::ICellStack> stack;
        std::unique_ptr<softwareConfig::StackStruct> props;
        float maxPower;
        float workingTime;

    public:
        Stack();
        Stack(std::unique_ptr<softwareConfig::StackStruct> softwareConfig, std::unique_ptr<interface::ICellStack> stack);

    };
}
