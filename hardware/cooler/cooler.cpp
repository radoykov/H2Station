#include "cooler.h"

hardware::CoreCooler::CoreCooler() : state(false) {
}

hardware::CoreCooler::~CoreCooler() {
}

bool hardware::CoreCooler::getState() const {
    return this->state;
}

void hardware::CoreCooler::setState(const bool state) {
    this->state = state;
}
