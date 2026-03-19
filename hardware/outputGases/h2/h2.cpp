#include "h2.h"

hardware::HydrogenTank::HydrogenTank() : temperature(20), valve(0), outerPressure(0), innerPressure(0), incomingFlow(0) {
}

hardware::HydrogenTank::HydrogenTank(std::unique_ptr<hardwareConfig::HydrogenStructure> s) : SuperClass(std::move(s),
        this, std::bind(&HydrogenTank::recvComnData, this, std::placeholders::_1),
        std::bind(&HydrogenTank::sendSyncData, this),
        std::bind(&HydrogenTank::recvSyncData, this, std::placeholders::_1)), outerPressure(0),
    innerPressure(0), temperature(config->temperature), valve(0), incomingFlow(0) {
}

hardware::HydrogenTank::~HydrogenTank() {
}

void hardware::HydrogenTank::updateInnerValues(float sec) {
    float openRatio = valve / 100.0f;

    float passedFlow = incomingFlow * openRatio;
    float blockedFlow = incomingFlow * (1.0f - openRatio);

    outerPressure += blockedFlow * OUTER_PRESSURE_GAIN * sec;

    innerPressure += passedFlow * INNER_PRESSURE_GAIN * sec;

    temperature += passedFlow * TEMP_GAIN * sec;
}

hardware::telemetrySendS hardware::HydrogenTank::sendTelemetryData() {
    static telemetrySendS telemetryData;
    telemetryData.set_valvepos(valve);
    telemetryData.set_innnerpressure(innerPressure);
    telemetryData.set_outerpressure(outerPressure);
    telemetryData.set_temperature(temperature);

    return telemetryData;
}

void hardware::HydrogenTank::recvComnData(const comndQRecvS &data) {
    if (data.command() == comndQRecvS::SetValve && data.value() >= 0 && data.value() <= 100) {
        this->valve = data.value();
    }
}

hardware::syncSendS hardware::HydrogenTank::sendSyncData() {
    static syncSendS syncData;
    return syncData;
}

void hardware::HydrogenTank::recvSyncData(const syncRecvS &data) {
    this->incomingFlow = data.incomingflowh2();
}

void hardware::HydrogenTank::updateObj(int millsec) {
    updateInnerValues(millsec / 1000.0f);
}


float hardware::HydrogenTank::getOuterPressure() const {
    return this->outerPressure;
}

float hardware::HydrogenTank::getInnerPressure() const {
    return this->innerPressure;
}

float hardware::HydrogenTank::getTemperature() const {
    return this->temperature;
}

int hardware::HydrogenTank::getValve() const {
    return this->valve;
}

void hardware::HydrogenTank::setOuterPressure(float outerPressure) {
    this->outerPressure = outerPressure;
}

void hardware::HydrogenTank::setInnerPressure(float innerPressure) {
    this->innerPressure = innerPressure;
}

void hardware::HydrogenTank::setTemperature(float temperature) {
    this->temperature = temperature;
}

void hardware::HydrogenTank::setValve(int val) {
    this->valve = val;
}
