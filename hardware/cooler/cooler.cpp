#include "cooler.h"

using namespace cooler;

CoreCooler::CoreCooler() : state(false) {
}

CoreCooler::~CoreCooler() {
}

bool CoreCooler::getState() const {
    return this->state;
}
