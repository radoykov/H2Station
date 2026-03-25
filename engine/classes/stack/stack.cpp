#include "stack.h"

software::Stack::Stack()
    : maxPower(0), workingTime(0) {
}

software::Stack::Stack(std::unique_ptr<softwareConfig::StackStruct> s)
    : Base(std::move(s)), maxPower(0), workingTime(0) {
}
