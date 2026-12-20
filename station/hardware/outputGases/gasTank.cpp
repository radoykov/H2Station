#include "gasTank.h"
#include <algorithm>

namespace {
    constexpr float kMsPerSecond = 1000.0f;
    constexpr float kValveClosed = 0.0f;
    constexpr float kValveOpen = 1.0f;
}

template<typename Traits>
hardware::GasTank<Traits>::GasTank(std::unique_ptr<hardwareConfig::GasTankStructure> configParam)
    : Base(std::move(configParam)), temperature(this->config->temperature) {
}

template<typename Traits>
void hardware::GasTank<Traits>::update(int elapsedMs) {
    const float seconds = elapsedMs / kMsPerSecond;
    accumulateGas(seconds);
    if (isRefueling()) {
        drawRefuelingGas(seconds);
    }
}

template<typename Traits>
void hardware::GasTank<Traits>::accumulateGas(float seconds) {
    const auto &cfg = *this->config;
    const float passedFlow = incomingFlow * valve;
    const float blockedFlow = incomingFlow * (kValveOpen - valve);

    // Only the gas held back by the valve builds pressure in front of it
    outerPressure += blockedFlow * cfg.outer_pressure_gain * seconds;
    outerPressure -= cfg.k_loose * seconds;
    outerPressure = std::clamp(outerPressure, 0.0, static_cast<double>(cfg.max_outer_pressure));

    innerPressure += passedFlow * cfg.inner_pressure_gain * seconds / cfg.capacity;
    temperature += passedFlow * cfg.temp_gain * seconds;
}

template<typename Traits>
void hardware::GasTank<Traits>::drawRefuelingGas(float seconds) {
    const auto &cfg = *this->config;
    innerPressure -= refuelingFlow * cfg.inner_pressure_gain * seconds;
    temperature -= refuelingFlow * cfg.temp_cooling_gain * seconds;
}

template<typename Traits>
typename hardware::GasTank<Traits>::TelemetryMsg hardware::GasTank<Traits>::makeTelemetry() const {
    TelemetryMsg msg;
    msg.set_valvepos(valve);
    // Field name typo is part of the shared protobuf contract (telemetry.proto)
    msg.set_innnerpressure(innerPressure);
    msg.set_outerpressure(outerPressure);
    msg.set_temperature(temperature);
    return msg;
}

template<typename Traits>
void hardware::GasTank<Traits>::applyCommand(const CommandMsg &command) {
    switch (command.command()) {
        case CommandMsg::SetValve:
            if (command.value() >= kValveClosed && command.value() <= kValveOpen) {
                valve = command.value();
            }
            break;
        case CommandMsg::StartRefueling:
            if (command.value() > 0) {
                refuelingFlow = command.value();
            }
            break;
        case CommandMsg::StopRefueling:
            refuelingFlow = 0.0f;
            break;
        default:
            break;
    }
}

template<typename Traits>
typename hardware::GasTank<Traits>::SyncOutMsg hardware::GasTank<Traits>::makeSyncOutput() const {
    SyncOutMsg msg;
    msg.set_valvepos(valve);
    return msg;
}

template<typename Traits>
void hardware::GasTank<Traits>::applySyncInput(const SyncInMsg &input) {
    incomingFlow = Traits::incomingFlow(input);
}

template<typename Traits>
double hardware::GasTank<Traits>::getOuterPressure() const {
    return outerPressure;
}

template<typename Traits>
double hardware::GasTank<Traits>::getInnerPressure() const {
    return innerPressure;
}

template<typename Traits>
float hardware::GasTank<Traits>::getTemperature() const {
    return temperature;
}

template<typename Traits>
float hardware::GasTank<Traits>::getValve() const {
    return valve;
}

template<typename Traits>
float hardware::GasTank<Traits>::getIncomingFlow() const {
    return incomingFlow;
}

template<typename Traits>
float hardware::GasTank<Traits>::getRefuelingFlow() const {
    return refuelingFlow;
}

template<typename Traits>
bool hardware::GasTank<Traits>::isRefueling() const {
    return refuelingFlow > 0.0f;
}

template<typename Traits>
void hardware::GasTank<Traits>::setOuterPressure(double value) {
    outerPressure = value;
}

template<typename Traits>
void hardware::GasTank<Traits>::setInnerPressure(double value) {
    innerPressure = value;
}

template<typename Traits>
void hardware::GasTank<Traits>::setTemperature(float value) {
    temperature = value;
}

template<typename Traits>
void hardware::GasTank<Traits>::setValve(float position) {
    valve = position;
}

template<typename Traits>
void hardware::GasTank<Traits>::setIncomingFlow(float value) {
    incomingFlow = value;
}

template<typename Traits>
void hardware::GasTank<Traits>::setRefuelingFlow(float value) {
    refuelingFlow = std::max(value, 0.0f);
}

template class hardware::GasTank<hardware::HydrogenTraits>;
template class hardware::GasTank<hardware::OxygenTraits>;
