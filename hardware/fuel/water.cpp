#include "water.h"

hardware::Water::Water() : flow(0.0f), temperature(25.0f), level(10.0f) {
    initCommunication(this);
}

hardware::Water::~Water() {
}

hardware::Water::Water(const std::string &id, std::unique_ptr<hardwareConfig::WaterStructure> structure)
    : Water() {
    this->id = id;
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

void hardware::Water::setFlow(const float flow) {
    this->flow = flow;
}

void hardware::Water::setLevel(const float level) {
    this->level = level;
}

void hardware::Water::setTemperature(const float temperature) {
    this->temperature = temperature;
    this->telemetryCommunication->send();
}


void hardware::Water::calculateFlow(float cellCurrentDensity) {
    int F = 96485; // C/mol
    float molarVolume = 0.018f; // L/mol (liquid)
    flow = (cellCurrentDensity * config->cellActiveArea / (2 * F)) * molarVolume; // Liters/s
}

void hardware::Water::updateObj() {
    //Need data form other class
    this->calculateFlow(2);
}
//interface::fuelTank::FuelTank hardware::Water::getData() {
interface::fuelTank::FuelTank hardware::Water::getData() {
    //Allocate only once and encapsulated in the method
    static interface::fuelTank::FuelTank itank;
    itank.set_flow(flow);
    itank.set_temperature(temperature);
    itank.set_level(level);
    return itank;
}
