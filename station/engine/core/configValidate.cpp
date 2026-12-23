#include "configValidate.h"
#include "logger.h"
#include <stdexcept>
#include <string>

namespace {

void require(bool cond, const std::string &module, const std::string &msg) {
    if (!cond) {
        core::log::error("[{}] config validation failed: {}", module, msg);
        throw std::runtime_error(module + ": " + msg);
    }
}

} // namespace

namespace config {

void validate(const softwareConfig::StackStruct &c) {
    const auto &n = c.name;
    require(c.min_temperature > -274.0f, n, "min_temperature below absolute zero");
    require(c.max_temperature > c.min_temperature, n, "max_temperature <= min_temperature");
    require(c.min_operating_temperature >= c.min_temperature, n, "min_operating_temperature < min_temperature");
    require(c.max_operating_temperature <= c.max_temperature, n, "max_operating_temperature > max_temperature");
    require(c.min_operating_temperature < c.max_operating_temperature, n, "min_operating_temperature >= max_operating_temperature");
    require(c.min_current_density >= 0.0f, n, "min_current_density < 0");
    require(c.max_current_density > c.min_current_density, n, "max_current_density <= min_current_density");
    require(c.min_voltage > 0.0f, n, "min_voltage <= 0");
    require(c.max_voltage > c.min_voltage, n, "max_voltage <= min_voltage");
    require(c.cell_count > 0, n, "cell_count <= 0");
}

void validate(const softwareConfig::WaterStruct &c) {
    const auto &n = c.name;
    require(c.min_temperature > -274.0f, n, "min_temperature below absolute zero");
    require(c.max_temperature > c.min_temperature, n, "max_temperature <= min_temperature");
    require(c.ideal_temperature_min >= c.min_temperature, n, "ideal_temperature_min < min_temperature");
    require(c.ideal_temperature_max <= c.max_temperature, n, "ideal_temperature_max > max_temperature");
    require(c.ideal_temperature_min < c.ideal_temperature_max, n, "ideal_temperature_min >= ideal_temperature_max");
    require(c.min_level >= 0.0f, n, "min_level < 0");
    require(c.max_flow >= c.min_flow, n, "max_flow < min_flow");
    require(c.max_pressure > c.min_pressure, n, "max_pressure <= min_pressure");
}

void validate(const softwareConfig::CoolerStruct &c) {
    const auto &n = c.name;
    require(c.min_temperature > -274.0f, n, "min_temperature below absolute zero");
    require(c.max_temperature > c.min_temperature, n, "max_temperature <= min_temperature");
}

void validate(const softwareConfig::H2Struct &c) {
    const auto &n = c.name;
    require(c.min_outer_pressure >= 0.0f, n, "min_outer_pressure < 0");
    require(c.max_outer_pressure > c.min_outer_pressure, n, "max_outer_pressure <= min_outer_pressure");
    require(c.min_inner_pressure >= 0.0f, n, "min_inner_pressure < 0");
    require(c.max_inner_pressure > c.min_inner_pressure, n, "max_inner_pressure <= min_inner_pressure");
    require(c.min_temperature > -274.0f, n, "min_temperature below absolute zero");
    require(c.max_temperature > c.min_temperature, n, "max_temperature <= min_temperature");
    require(c.min_valve_pos >= 0.0f, n, "min_valve_pos < 0");
    require(c.max_valve_pos > c.min_valve_pos, n, "max_valve_pos <= min_valve_pos");
    require(c.max_valve_pos <= 1.0f, n, "max_valve_pos > 1.0");
}

void validate(const softwareConfig::O2Struct &c) {
    const auto &n = c.name;
    require(c.min_outer_pressure >= 0.0f, n, "min_outer_pressure < 0");
    require(c.max_outer_pressure > c.min_outer_pressure, n, "max_outer_pressure <= min_outer_pressure");
    require(c.min_inner_pressure >= 0.0f, n, "min_inner_pressure < 0");
    require(c.max_inner_pressure > c.min_inner_pressure, n, "max_inner_pressure <= min_inner_pressure");
    require(c.min_temperature > -274.0f, n, "min_temperature below absolute zero");
    require(c.max_temperature > c.min_temperature, n, "max_temperature <= min_temperature");
    require(c.min_valve_pos >= 0.0f, n, "min_valve_pos < 0");
    require(c.max_valve_pos > c.min_valve_pos, n, "max_valve_pos <= min_valve_pos");
    require(c.max_valve_pos <= 1.0f, n, "max_valve_pos > 1.0");
}

} // namespace config
