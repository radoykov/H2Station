#include "stack.h"
#include <algorithm>
#include <cmath>

namespace {
    constexpr double kMsPerSecond = 1000.0;
}

hardware::CellStack::CellStack(std::unique_ptr<hardwareConfig::CellStackStructure> configParam)
    : HardwareModule(std::move(configParam)), cells(config->cellCount),
      temperature(config->initial_temperature), coolantTemperature(config->initial_temperature) {
    calculateVoltage();
}

void hardware::CellStack::calculateVoltage() {
    float sum = 0.0f;
    for (auto &cell: cells) {
        cell.calculateVoltage(temperature, cellCurrentDensity);
        sum += cell.getVoltage();
    }
    voltage = sum;
}

float hardware::CellStack::getTemperature() const {
    return temperature;
}

float hardware::CellStack::getVoltage() const {
    return voltage;
}

float hardware::CellStack::getCurrentDensity() const {
    return cellCurrentDensity;
}

float hardware::CellStack::getElectrodeArea() const {
    return static_cast<float>(config->cellActiveArea * config->cellCount);
}

void hardware::CellStack::setTemperature(float value) {
    temperature = value;
}

void hardware::CellStack::setVoltage(float value) {
    voltage = value;
}

void hardware::CellStack::setCurrentDensity(float value) {
    cellCurrentDensity = value;
}

void hardware::CellStack::updateTemperature(double seconds) {
    if (cells.empty()) return;

    const double current = cellCurrentDensity * config->cellActiveArea;

    // All cells see the same operating point, so one cell times the count is the stack heat
    const double heatGenerated = current * (cells.front().getVoltage() - config->thermoneutralVoltage) *
                                 static_cast<double>(cells.size());
    // C * dT/dt = Qgen - G * (T - Tcoolant) relaxes exponentially towards Tcoolant + Qgen / G
    // with time constant C / G; using the exact solution keeps any step size stable
    const double conductance = config->passiveCooling + config->coolantCooling * coolantFlow;
    const double equilibrium = coolantTemperature + heatGenerated / conductance;
    const double timeConstant = config->thermalCapacitance / conductance;

    temperature = static_cast<float>(equilibrium + (temperature - equilibrium) * std::exp(-seconds / timeConstant));
    temperature = std::clamp(temperature, config->initial_temperature, config->max_temperature);
}

interface::telemetry::StackData hardware::CellStack::makeTelemetry() const {
    interface::telemetry::StackData msg;
    msg.set_currentdensity(cellCurrentDensity);
    // The cells are in series, so they all carry the same current
    msg.set_current(cellCurrentDensity * static_cast<float>(config->cellActiveArea));
    msg.set_temperature(temperature);
    msg.set_voltage(voltage);
    return msg;
}

void hardware::CellStack::update(int elapsedMs) {
    calculateVoltage();
    updateTemperature(elapsedMs / kMsPerSecond);
}

void hardware::CellStack::applyCommand(const interface::commands::Stack &command) {
    if (command.command() == interface::commands::Stack::SetCurrentDensity) {
        cellCurrentDensity = command.value();
    }
}

interface::controller::StackDataIn hardware::CellStack::makeSyncOutput() const {
    interface::controller::StackDataIn msg;
    msg.set_cellcurrentdensity(cellCurrentDensity);
    msg.set_temperature(temperature);
    return msg;
}

void hardware::CellStack::applySyncInput(const interface::controller::StackDataOut &input) {
    coolantTemperature = input.coolanttemperature();
    coolantFlow = input.coolantflow();
}
