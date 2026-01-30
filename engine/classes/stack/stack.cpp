#include "stack.h"

software::Stack::Stack()
    : stack(nullptr), props(nullptr), maxPower(0), workingTime(0) {
}

software::Stack::Stack(std::unique_ptr<softwareConfig::StackStructure> softwareConfig,
                       std::unique_ptr<interface::ICellStack> istack)
    : Stack() {
    props = std::move(softwareConfig);
    stack = std::move(istack);
}