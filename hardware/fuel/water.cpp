#include "water.h"

hardware::Water::Water() : temperature(25.0f), level(10.0f), flow(0.0f) {
}

float hardware::Water::getLevel() const {
    return this->level;
}

float hardware::Water::getTemperature() const {
    return this->temperature;
}

float hardware::Water::getFlow() const {
    return this->flow;
}

void hardware::Water::calculateFlow() {
    int F = 96485; // C/mol,
    double molarVolume = 24.45;
    //from spec. FILE
    flow = (2 * 200 / (2 * F)) * molarVolume;
    //(cellCurrentDensity * cellActiveArea / (2 * F)) * molarVolume; // Liters/s
}