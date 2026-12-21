#include "water.h"

namespace {
    constexpr float kMsPerSecond = 1000.0f;
    constexpr float kMlPerLiter = 1000.0f;
    // Pressure change per second per unit of supply surplus reported by the controller
    // (10 per 20 ms simulation step)
    constexpr float kPressureResponse = 500.0f;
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
    // Integrated over simulated time, so a faster simulation also moves the pressure faster
    pressure += kPressureResponse * supplySurplus * seconds;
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
    supplySurplus = input.pressure();
}
