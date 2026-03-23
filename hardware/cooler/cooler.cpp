#include "cooler.h"

hardware::Cooler::Cooler() : temperature(20), flow(0), stackTemp(20) {
}

hardware::Cooler::Cooler(std::unique_ptr<hardwareConfig::CoolerStructure> structure) : SuperClass(std::move(structure),
        this, std::bind(&Cooler::recvComnData, this, std::placeholders::_1),
        std::bind(&Cooler::sendSyncData, this),
        std::bind(&Cooler::recvSyncData, this, std::placeholders::_1)), temperature(config->initial_temperature),
    flow(0), stackTemp(config->stack_t_initial) {
}

hardware::Cooler::~Cooler() {
}

float hardware::Cooler::getTemperature() const {
    return this->temperature;
}

float hardware::Cooler::getFlow() const {
    return this->flow;
}

void hardware::Cooler::setTemperature(float temperature) {
    this->temperature = temperature;
}

void hardware::Cooler:: setFlow(float flow) {
    this->flow = flow;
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
    stackTemp = data.stacktemperature();
}

void hardware::Cooler::updateObj(int millisec) {
    float dt = millisec / 1000.0f;

    if (flow <= 0.001f) {
        // Natural cooling when pump is off
        temperature -= 0.01f * dt;
    } else {
        float heatGain = flow * (stackTemp - temperature) * config->k_exchange;
        float heatLoss = flow * (temperature - config->initial_temperature) * config->k_cooling;

        temperature += (heatGain - heatLoss) * dt;
    }
    temperature = std::clamp(temperature, config->min_operating_temperature, config->max_operating_temperature);
}
