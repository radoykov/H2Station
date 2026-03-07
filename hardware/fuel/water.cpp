#include "water.h"

hardware::Water::Water() : flow(0.0f), temperature(25.0f), level(10.0f), cellCurrentDensity(0) {
}

hardware::Water::Water(std::unique_ptr<configS> structure)
    : SuperClass(std::move(structure), this, std::bind(&Water::recvComnQData, this, std::placeholders::_1), std::bind(&Water::comnCommitData, this),
                 std::bind(&Water::retrieveData, this, std::placeholders::_1)), flow(0.0f), temperature(25.0f),
      level(10.0f), cellCurrentDensity(0) {
}

hardware::Water::~Water() {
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
}


void hardware::Water::calculateFlow() {
    int F = 96485; // C/mol
    float molarVolume = 0.018f; // L/mol (liquid)
    flow = (cellCurrentDensity * config->cellActiveArea / (2 * F)) * molarVolume; // Liters/s
}

void hardware::Water::updateObj() {
    //Need data from other class
    this->calculateFlow();
}

hardware::telemetrySendS hardware::Water::getData() {
    //Allocate only once and encapsulated in the method
    static telemetrySendS itank;
    itank.set_flow(getFlow());
    itank.set_temperature(getTemperature());
    itank.set_level(getLevel());
    return itank;
}

void hardware::Water::recvComnQData(const comndQRecvS &data) {
    if (data.command() == comndQRecvS::SetWaterFlow) {
        this->setFlow(data.value());
    }
}

hardware::syncSendS hardware::Water::comnCommitData() {
    static syncSendS clockData;
    clockData.set_state(this->status);
    return clockData;
}

void hardware::Water::retrieveData(const syncRecvS &data) {
    this->cellCurrentDensity = data.cellcurrentdensity();
}
