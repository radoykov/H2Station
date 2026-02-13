#include "water.h"

hardware::Water::Water() : flow(0.0f), temperature(25.0f), level(0.0f) {
}

hardware::Water::~Water() {
}

hardware::Water::Water(std::unique_ptr<hardwareConfig::WaterStructure> structure)
    : Water() {
    config = std::move(structure);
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

void hardware::Water::calculateFlow(float cellCurrentDensity) {
    int F = 96485; // C/mol
    float molarVolume = 0.018f; // L/mol (liquid)
    flow = (cellCurrentDensity * config->cellActiveArea / (2 * F)) * molarVolume; // Liters/s
}

void hardware::Water::update() {
    //Need data form other class
    this->calculateFlow(2);
}
