#pragma once
#include <memory>
#include "../../config/stack.h"
#include "classes/base/base.h"

namespace software {
    class Stack : Base<softwareConfig::StackStruct> {
    private:
        float maxPower;
        float workingTime;

    public:
        Stack();

        explicit Stack(std::unique_ptr<softwareConfig::StackStruct> s);
    };
}
