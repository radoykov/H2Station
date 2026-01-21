#include "water.h"

using namespace fuel;

Water::Water() : temperature(25), level(10) {
}

Water::~Water() {
}

float Water::getLevel() const {
    return this->level;
}

float Water::getTemperature() const {
    return this->temperature;
}
