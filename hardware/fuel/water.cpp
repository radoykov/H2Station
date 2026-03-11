#include "water.h"

hardware::Water::Water() : flow(0.0f), temperature(25.0f), level(10.0f), cellCurrentDensity(0), pressure(0) {
}

hardware::Water::Water(std::unique_ptr<configS> structure)
    : SuperClass(std::move(structure), this, std::bind(&Water::recvComnData, this, std::placeholders::_1),
                 std::bind(&Water::sendSyncData, this),
                 std::bind(&Water::recvSyncData, this, std::placeholders::_1)), flow(0.0f), temperature(25.0f),
      level(10.0f), cellCurrentDensity(0), pressure(0) {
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

float hardware::Water::getPressure() const {
    return this->pressure;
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

void hardware::Water::setPressure(const float pressure) {
    this->pressure = pressure;
}

void hardware::Water::updateObj(int millsecUpdate) {
    this->level - this->flow * std::chrono::duration<double>(millsecUpdate).count();
}

hardware::telemetrySendS hardware::Water::sendTelemetryData() {
    //Allocate only once and encapsulated in the method
    static telemetrySendS itank;
    itank.set_flow(this->flow);
    itank.set_temperature(this->temperature);
    itank.set_level(this->level);
    return itank;
}

void hardware::Water::recvComnData(const comndQRecvS &data) {
    if (data.command() == comndQRecvS::SetWaterFlow) {
        this->setFlow(data.value());
    }
}

hardware::syncSendS hardware::Water::sendSyncData() {
    static syncSendS clockData;
    clockData.set_flow(this->flow);
    return clockData;
}

void hardware::Water::recvSyncData(const syncRecvS &data) {
    //Calculate pressure difference
    float delta = this->flow - data.flow();
    this->pressure += delta * FLOW_TO_PRESSURE;
}
