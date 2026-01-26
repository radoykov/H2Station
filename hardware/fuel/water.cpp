#include "water.h"

using namespace fuel;

Water::Water() : temperature(25.0f), level(10.0f), flow(0.0f) {
}

float Water::getLevel() const {
    return this->level;
}

float Water::getTemperature() const {
    return this->temperature;
}

float Water::getFlow() const {
    return this->flow;
}

void Water::calculateFlow() {
    int F = 96485; // C/mol,
    double molarVolume = 24.45;
    //from spec. FILE
    flow = (2 * 200 / (2 * F)) * molarVolume;//(cellCurrentDensity * cellActiveArea / (2 * F)) * molarVolume; // Liters/s
}