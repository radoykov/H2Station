#include "cooler.h"
#include <algorithm>
#include <cmath>

namespace {
    constexpr float kMsPerSecond = 1000.0f;
    // Below this flow the pump is considered off
    constexpr float kPumpOffFlow = 0.001f;
    // deg C per second lost to the environment while the pump is off
    constexpr float kNaturalCoolingRate = 0.01f;
}

hardware::Cooler::Cooler(std::unique_ptr<hardwareConfig::CoolerStructure> configParam)
    : HardwareModule(std::move(configParam)), temperature(config->initial_temperature),
      stackTemperature(config->stack_t_initial) {
}

float hardware::Cooler::getTemperature() const {
    return temperature;
}

float hardware::Cooler::getFlow() const {
    return flow;
}

void hardware::Cooler::setTemperature(float value) {
    temperature = value;
}

void hardware::Cooler::setFlow(float value) {
    flow = value;
}

interface::telemetry::Cooler hardware::Cooler::makeTelemetry() const {
    interface::telemetry::Cooler msg;
    msg.set_temperature(temperature);
    msg.set_flow(flow);
    return msg;
}

void hardware::Cooler::applyCommand(const interface::commands::Cooler &command) {
    if (command.command() == interface::commands::Cooler::SetFluidFlow) {
        setFlow(command.value());
    }
}

interface::controller::CoolerDataIn hardware::Cooler::makeSyncOutput() const {
    interface::controller::CoolerDataIn msg;
    msg.set_temperature(temperature);
    msg.set_flow(flow);
    return msg;
}

void hardware::Cooler::applySyncInput(const interface::controller::CoolerDataOut &input) {
    stackTemperature = input.stacktemperature();
}

void hardware::Cooler::update(int elapsedMs) {
    const float seconds = elapsedMs / kMsPerSecond;

    if (flow <= kPumpOffFlow) {
        temperature -= kNaturalCoolingRate * seconds;
    } else {
        // dT/dt = exchangeRate * (Tstack - T) - coolingRate * (T - Tambient) relaxes exponentially
        // towards a weighted mean of both; using the exact solution keeps any step size stable
        const float exchangeRate = flow * config->k_exchange;
        const float coolingRate = flow * config->k_cooling;
        const float relaxationRate = exchangeRate + coolingRate;
        const float equilibrium =
                (exchangeRate * stackTemperature + coolingRate * config->initial_temperature) / relaxationRate;
        temperature = equilibrium + (temperature - equilibrium) * std::exp(-relaxationRate * seconds);
    }
    temperature = std::clamp(temperature, config->min_operating_temperature, config->max_operating_temperature);
}
