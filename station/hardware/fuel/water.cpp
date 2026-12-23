#include "water.h"
#include <algorithm>
#include <cmath>

namespace {
    constexpr float kMsPerSecond = 1000.0f;
    constexpr float kMlPerLiter = 1000.0f;
    // Steady line pressure per mL/s of unused feed: a tank at full flow (60 mL/s) with no
    // consumption reaches 5.4 bar, just inside the engine's tightest limit of 6 bar
    constexpr float kPressurePerSurplus = 0.09f; // bar / (mL/s)
    constexpr float kPressureTimeConstant = 5.0f; // s
    constexpr float kTankVolume = 10.0f; // L
    // The mains valve opens below this level and stays open until the tank is full
    constexpr float kRefillStartLevel = 6.0f; // L
    constexpr float kRefillRate = 0.10f; // L/s, more than the pump can take out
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
    if (level < kRefillStartLevel) refilling = true;
    if (refilling) level += kRefillRate * seconds;
    if (level >= kTankVolume) refilling = false;
    level = std::clamp(level, 0.0f, kTankVolume);

    // Settles exponentially towards the pressure the current surplus can hold; exact for any step size
    const float equilibrium = kPressurePerSurplus * supplySurplus;
    pressure = equilibrium + (pressure - equilibrium) * std::exp(-seconds / kPressureTimeConstant);
}

interface::telemetry::FuelTank hardware::Water::makeTelemetry() const {
    interface::telemetry::FuelTank msg;
    msg.set_flow(flow);
    msg.set_temperature(temperature);
    msg.set_level(level);
    msg.set_pressure(pressure);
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
