#include "o2.h"

hardware::OxygenTank::OxygenTank() : outerPressure(0), innerPressure(0), temperature(20), valve(0), incomingFlow(0) {
}

hardware::OxygenTank::OxygenTank(std::unique_ptr<hardwareConfig::OxygenStructure> s) : SuperClass(std::move(s),
        this, std::bind(&OxygenTank::recvComnData, this, std::placeholders::_1),
        std::bind(&OxygenTank::sendSyncData, this),
        std::bind(&OxygenTank::recvSyncData, this, std::placeholders::_1)), outerPressure(0),
    innerPressure(0), temperature(config->temperature), valve(0), incomingFlow(0) {
}

hardware::OxygenTank::~OxygenTank() {
}

void hardware::OxygenTank::updateInnerValues(float sec) {
    float openRatio = valve / 100.0f;

    float passedFlow = incomingFlow * openRatio;
    float blockedFlow = incomingFlow * (1.0f - openRatio);

    outerPressure += blockedFlow * OUTER_PRESSURE_GAIN * sec;

    innerPressure += passedFlow * INNER_PRESSURE_GAIN * sec;

    temperature += passedFlow * TEMP_GAIN * sec;
}

hardware::telemetrySendS hardware::OxygenTank::sendTelemetryData() {
    static telemetrySendS telemetryData;
    telemetryData.set_valvepos(valve);
    telemetryData.set_innnerpressure(innerPressure);
    telemetryData.set_outerpressure(outerPressure);
    telemetryData.set_temperature(temperature);

    return telemetryData;
}

void hardware::OxygenTank::recvComnData(const comndQRecvS &data) {
    if (data.command() == comndQRecvS::SetValve && data.value() >= 0 && data.value() <= 100) {
        this->valve = data.value();
    }
}

hardware::syncSendS hardware::OxygenTank::sendSyncData() {
    static syncSendS syncData;
    return syncData;
}

void hardware::OxygenTank::recvSyncData(const syncRecvS &data) {
    this->incomingFlow = data.incomingflowo2();
}

void hardware::OxygenTank::updateObj(int millsec) {
    updateInnerValues(std::chrono::duration<float>(static_cast<int>(millsec)));
}


float hardware::OxygenTank::getOuterPressure() const {
    return this->outerPressure;
}

float hardware::OxygenTank::getInnerPressure() const {
    return this->innerPressure;
}

float hardware::OxygenTank::getTemperature() const {
    return this->temperature;
}

int hardware::OxygenTank::getValve() const {
    return this->valve;
}

void hardware::OxygenTank::setOuterPressure(float outerPressure) {
    this->outerPressure = outerPressure;
}

void hardware::OxygenTank::setInnerPressure(float innerPressure) {
    this->innerPressure = innerPressure;
}

void hardware::OxygenTank::setTemperature(float temperature) {
    this->temperature = temperature;
}

void hardware::OxygenTank::setValve(int val) {
    this->valve = val;
}
