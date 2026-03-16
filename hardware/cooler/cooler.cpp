#include "cooler.h"

hardware::Cooler::Cooler() : temperature(20), flow(0), stackTemp(20), pressure(0) {
}

hardware::Cooler::Cooler(std::unique_ptr<hardwareConfig::CoolerStructure> structure) : SuperClass(std::move(structure),
        this, std::bind(&Cooler::recvComnData, this, std::placeholders::_1),
        std::bind(&Cooler::sendSyncData, this),
        std::bind(&Cooler::recvSyncData, this, std::placeholders::_1)), temperature(config->initial_temperature),
    flow(0), stackTemp(config->stack_t_initial), pressure(0) {
}

hardware::Cooler::~Cooler() {
}

float hardware::Cooler::getTemperature() const {
    return this->temperature;
}

float hardware::Cooler::getFlow() const {
    return this->flow;
}

float hardware::Cooler::getPressure() const {
    return this->pressure;
}

void hardware::Cooler::setTemperature(float temperature) {
    this->temperature = temperature;
}

void hardware::Cooler::setFlow(float flow) {
    this->flow = flow;
}

void hardware::Cooler::setPressure(float pressure) {
    this->pressure = pressure;
}

hardware::telemetrySendS hardware::Cooler::sendTelemetryData() {
    static telemetrySendS sendData;
    sendData.set_temperature(temperature);
    sendData.set_flow(flow);
    return sendData;
}

void hardware::Cooler::recvComnData(const comndQRecvS &data) {
    if (data.command() == comndQRecvS::SetFluidFlow) {
        this->setFlow(data.value());
    }
}

hardware::syncSendS hardware::Cooler::sendSyncData() {
    static syncSendS sendData;
    sendData.set_temperature(temperature);
    sendData.set_flow(flow);
    return sendData;
}

void hardware::Cooler::recvSyncData(const syncRecvS &data) {
    this->pressure += data.pressure();
    stackTemp = data.stacktemperature();
}

void hardware::Cooler::updateObj(int millisec) {
    float dt = millisec / 1000.0f;

    static float ambient = 25.0f;
    static float k_exchange = 0.3f; // stack heat exchange
    static float k_cooling = 0.5f; // radiator cooling
    if (flow == 0) {
        temperature -= 0.01;
    } else {
        temperature += flow * (stackTemp - temperature) * k_exchange * dt;
        temperature -= flow * (temperature - ambient) * k_cooling * dt;
    }
    if (temperature > config->max_operating_temperature)
        temperature = config->max_operating_temperature;
    else if (temperature < config->min_operating_temperature)
        temperature = config->min_operating_temperature;
}
