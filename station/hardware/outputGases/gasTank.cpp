#include "gasTank.h"
#include <algorithm>
#include <cmath>

namespace {
    constexpr float kMsPerSecond = 1000.0f;
    constexpr float kGramsPerKg = 1000.0f;
    constexpr double kLineTimeConstant = 30.0; // s, pressure in front of the valve
    constexpr double kThermalTimeConstant = 600.0; // s, gas against the tank wall
    constexpr float kValveClosed = 0.0f;
    constexpr float kValveOpen = 1.0f;

    // Exact first-order approach to a target, stable for any step size
    double relax(double value, double target, double seconds, double timeConstant) {
        return target + (value - target) * std::exp(-seconds / timeConstant);
    }
}

template<typename Traits>
hardware::GasTank<Traits>::GasTank(std::unique_ptr<hardwareConfig::GasTankStructure> configParam)
    : Base(std::move(configParam)), temperature(this->config->temperature),
      innerPressure(this->config->pressure) {
}

template<typename Traits>
void hardware::GasTank<Traits>::update(int elapsedMs) {
    const auto &cfg = *this->config;
    const float seconds = elapsedMs / kMsPerSecond;
    const float passedFlow = incomingFlow * valve;
    const float blockedFlow = incomingFlow * (kValveOpen - valve);
    // An empty tank has nothing left to draw
    const float drawnFlow = innerPressure > 0.0 ? refuelingFlow : 0.0f;

    // Only the gas held back by the valve builds pressure in front of it
    outerPressure = relax(outerPressure, blockedFlow * cfg.outer_pressure_gain, seconds, kLineTimeConstant);

    const double barPerGram = cfg.max_pressure / (cfg.capacity * kGramsPerKg);
    innerPressure = std::max(innerPressure + (passedFlow - drawnFlow) * barPerGram * seconds, 0.0);

    const float heating = passedFlow * cfg.temp_gain - drawnFlow * cfg.temp_cooling_gain;
    temperature = static_cast<float>(relax(temperature, cfg.temperature + heating, seconds, kThermalTimeConstant));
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
