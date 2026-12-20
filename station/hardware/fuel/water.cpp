#include "water.h"

namespace {
    constexpr float kMsPerSecond = 1000.0f;
    constexpr float kMlPerLiter = 1000.0f;
    // How strongly the supply/demand imbalance reported by the controller moves tank pressure
    constexpr float kPressureResponse = 10.0f;
}

hardware::Water::Water(std::unique_ptr<hardwareConfig::WaterStructure> configParam)
    : HardwareModule(std::move(configParam)) {
}

float hardware::Water::getLevel() const {
    return level;
}

float hardware::Water::getTemperature() const {
    return temperature;
}

float hardware::Water::getFlow() const {
    return flow;
}

float hardware::Water::getPressure() const {
    return pressure;
}

void hardware::Water::setFlow(float value) {
    flow = value;
}

void hardware::Water::setLevel(float value) {
    level = value;
}

void hardware::Water::setTemperature(float value) {
    temperature = value;
}

void hardware::Water::setPressure(float value) {
    pressure = value;
}

void hardware::Water::update(int elapsedMs) {
    const float seconds = elapsedMs / kMsPerSecond;
    level -= flow * seconds / kMlPerLiter;
}

interface::telemetry::FuelTank hardware::Water::makeTelemetry() const {
    interface::telemetry::FuelTank msg;
    msg.set_flow(flow);
    msg.set_temperature(temperature);
    msg.set_level(level);
    return msg;
}

void hardware::Water::applyCommand(const interface::commands::WaterTank &command) {
    if (command.command() == interface::commands::WaterTank::SetWaterFlow) {
        setFlow(command.value());
    }
}

interface::controller::WaterTankDataIn hardware::Water::makeSyncOutput() const {
    interface::controller::WaterTankDataIn msg;
    msg.set_flow(flow);
    return msg;
}

void hardware::Water::applySyncInput(const interface::controller::WaterTankDataOut &input) {
    pressure += kPressureResponse * input.pressure();
}
