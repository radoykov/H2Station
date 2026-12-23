#include "stack.h"
#include <algorithm>

namespace {
    // Electrochemical constants for water electrolysis.
    constexpr float kFaraday = 96485.0f;           // C/mol
    constexpr float kH2MolarMassKg = 2.016e-3f;    // kg/mol
    constexpr float kThermoneutralVoltage = 1.48f; // V per cell (HHV basis)
}

software::Stack::Stack(std::unique_ptr<softwareConfig::StackStruct> cfg, std::shared_ptr<store::IStackStore> st)
    : Base(std::move(cfg), std::move(st)) {
}

// Zero is always allowed — it is the shutdown command the SafetyMonitor relies on.
bool software::Stack::setCurrentDensity(float value) {
    if (value == 0.0f ||
        (value >= props->min_current_density && value <= props->max_current_density)) {
        store->setStackCurrentDensity(getId(), value);
        return true;
    }
    return false;
}

softwareConfig::StackData software::Stack::getData() const { return store->getStack(getId()); }

float software::Stack::getTemperature() const { return getData().temperature; }
float software::Stack::getCurrentDensity() const { return getData().currentDensity; }
float software::Stack::getCurrent() const { return getData().current; }
float software::Stack::getVoltage() const { return getData().voltage; }

// Electrical input power (kW) currently drawn by the stack.
float software::Stack::getPowerKw() const {
    const auto d = getData();
    return d.voltage * d.current / 1000.0f;
}

float software::Stack::getHydrogenRateKgPerHour() const {
    const auto d = getData();
    if (d.current <= 0.0f) return 0.0f;

    const float cells = static_cast<float>(std::max(1, props->cell_count));
    const float kgPerSecond = cells * d.current * kH2MolarMassKg / (2.0f * kFaraday);
    return kgPerSecond * 3600.0f;
}

// Voltage efficiency (0-1) vs. the thermoneutral voltage, HHV basis.
float software::Stack::getEfficiency() const {
    const auto d = getData();
    if (d.voltage <= 0.0f) return 0.0f;

    const float cells = static_cast<float>(std::max(1, props->cell_count));
    return std::min(1.0f, kThermoneutralVoltage * cells / d.voltage);
}

// Fraction (0-1) of the maximum allowed current density in use.
float software::Stack::getLoadFactor() const {
    if (props->max_current_density <= 0.0f) return 0.0f;
    return std::clamp(getCurrentDensity() / props->max_current_density, 0.0f, 1.0f);
}

float software::Stack::getMinCurrentDensity() const { return props->min_current_density; }
float software::Stack::getMaxCurrentDensity() const { return props->max_current_density; }
float software::Stack::getMaxOperatingTemperature() const { return props->max_operating_temperature; }

bool software::Stack::isTemperatureSafe() const {
    float t = getTemperature();
    return t >= props->min_temperature && t <= props->max_temperature;
}

bool software::Stack::isTemperatureIdeal() const {
    float t = getTemperature();
    return t >= props->min_operating_temperature && t <= props->max_operating_temperature;
}

// Below min_current_density is idle, not a hazard — only over-max trips.
bool software::Stack::isCurrentDensitySafe() const {
    float c = getCurrentDensity();
    return c >= 0.0f && c <= props->max_current_density;
}

// Config voltage limits are per cell. Below the operating current density the
// stack is idle or still ramping (the store's rolling average dilutes fresh
// values), so the band is only checked once production is established.
bool software::Stack::isVoltageSafe() const {
    const auto d = getData();
    if (d.currentDensity < props->min_current_density || d.voltage <= 0.0f) return true;
    const float vCell = d.voltage / static_cast<float>(std::max(1, props->cell_count));
    return vCell >= props->min_voltage && vCell <= props->max_voltage;
}

software::ModuleType software::Stack::type() const { return ModuleType::Stack; }

software::ModuleDescriptor software::Stack::describe() const {
    ModuleDescriptor d{segmentOf(type()), getId(), getName(), configJson(), {}};
    d.gauges = {
        {"temperature", getTemperature()},
        {"current_density", getCurrentDensity()},
        {"current", getCurrent()},
        {"voltage", getVoltage()},
        {"power_kw", getPowerKw()},
        {"hydrogen_kg_per_hour", getHydrogenRateKgPerHour()},
        {"efficiency", getEfficiency()},
        {"load_factor", getLoadFactor()},
    };
    return d;
}

bool software::Stack::setParameter(Param p, double value) {
    if (p != Param::CurrentDensity) return false;
    return setCurrentDensity(static_cast<float>(value));
}

void software::Stack::safeStop() { store->setStackCurrentDensity(getId(), 0.0f); }
