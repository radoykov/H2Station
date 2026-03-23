#include "h2.h"

hardware::HydrogenTank::HydrogenTank() : temperature(20), valve(0), outerPressure(0), innerPressure(0),
                                         incomingFlow(0), isRefueling(false), refuelingFlow(0) {
}

hardware::HydrogenTank::HydrogenTank(std::unique_ptr<hardwareConfig::HydrogenStructure> s) : SuperClass(std::move(s),
        this, std::bind(&HydrogenTank::recvComnData, this, std::placeholders::_1),
        std::bind(&HydrogenTank::sendSyncData, this),
        std::bind(&HydrogenTank::recvSyncData, this, std::placeholders::_1)), outerPressure(0),
    innerPressure(0), temperature(config->temperature), valve(0), incomingFlow(0), isRefueling(false),
    refuelingFlow(0) {
}

hardware::HydrogenTank::~HydrogenTank() {
}

void hardware::HydrogenTank::updateInnerValues(float sec) {
    float openRatio = valve / 100.0f;

    float passedFlow = incomingFlow * openRatio;
    float blockedFlow = incomingFlow * (1.0f - openRatio);

    outerPressure += blockedFlow * config->outer_pressure_gain * sec;
    innerPressure += (passedFlow * config->inner_pressure_gain * sec) / config->capacity;
    temperature += passedFlow * config->temp_gain * sec;
    outerPressure -= config->k_loose * sec;


    //Cheching only inner tube max pressure
    if (outerPressure > config->max_outer_pressure) outerPressure = config->max_outer_pressure;

    //Non-negative
    if (outerPressure < 0) outerPressure = 0;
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
    if (data.command() == comndQRecvS::StartRefueling && data.value() > 0) {
        refuelingFlow = data.value();
        isRefueling = true;
    }
    if (data.command() == comndQRecvS::StopRefueling) {
        refuelingFlow = 0;
        isRefueling = false;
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
    if (isRefueling) {
        refueling(millsec / 1000.0f);
    }
}

double hardware::HydrogenTank::getOuterPressure() const {
    return this->outerPressure;
}

double hardware::HydrogenTank::getInnerPressure() const {
    return this->innerPressure;
}

float hardware::HydrogenTank::getTemperature() const {
    return this->temperature;
}

int hardware::HydrogenTank::getValve() const {
    return this->valve;
}

float hardware::HydrogenTank::getRefuelingFlow() const {
    return this->refuelingFlow;
}

void hardware::HydrogenTank::setOuterPressure(double outerPressure) {
    this->outerPressure = outerPressure;
}

void hardware::HydrogenTank::setInnerPressure(double innerPressure) {
    this->innerPressure = innerPressure;
}

void hardware::HydrogenTank::setTemperature(float temperature) {
    this->temperature = temperature;
}

void hardware::HydrogenTank::setValve(int val) {
    this->valve = val;
}

void hardware::HydrogenTank::setRefuelingFlow(float refuelingFlow) {
    if (refuelingFlow > 0) {
        this->refuelingFlow = refuelingFlow;
        this->isRefueling = true;
    } else {
        this->refuelingFlow = 0;
        this->isRefueling = false;
    }
}

void hardware::HydrogenTank::refueling(float sec) {
    innerPressure -= refuelingFlow * config->inner_pressure_gain * sec;
    temperature -= refuelingFlow * config->temp_cooling_gain * sec;
}
