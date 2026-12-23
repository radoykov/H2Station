#include "cooler.h"
#include <algorithm>

software::Cooler::Cooler(std::unique_ptr<softwareConfig::CoolerStruct> cfg, std::shared_ptr<store::ICoolerStore> st)
    : Base(std::move(cfg), std::move(st)) {
}

void software::Cooler::setFluidFlow(float value) { store->setCoolerFlow(getId(), value); }

softwareConfig::CoolerData software::Cooler::getData() const { return store->getCooler(getId()); }

float software::Cooler::getTemperature() const { return getData().temperature; }
float software::Cooler::getFlow() const { return getData().flow; }

// Degrees C left before the coolant hits its maximum temperature.
float software::Cooler::getThermalHeadroom() const {
    return props->max_temperature - getTemperature();
}

// Position (0-1) of the coolant temperature inside its allowed band.
float software::Cooler::getThermalLoad() const {
    const float span = props->max_temperature - props->min_temperature;
    if (span <= 0.0f) return 0.0f;
    return std::clamp((getTemperature() - props->min_temperature) / span, 0.0f, 1.0f);
}

bool software::Cooler::isTemperatureSafe() const {
    float t = getTemperature();
    return t >= props->min_temperature && t <= props->max_temperature;
}

software::ModuleType software::Cooler::type() const { return ModuleType::Cooler; }

software::ModuleDescriptor software::Cooler::describe() const {
    ModuleDescriptor d{segmentOf(type()), getId(), getName(), configJson(), {}};
    d.gauges = {
        {"temperature", getTemperature()},
        {"flow", getFlow()},
        {"thermal_headroom", getThermalHeadroom()},
        {"thermal_load", getThermalLoad()},
    };
    return d;
}

// Coolers carry no configured flow band; reject negatives, otherwise pass through.
bool software::Cooler::setParameter(Param p, double value) {
    if (p != Param::Flow || value < 0.0) return false;
    setFluidFlow(static_cast<float>(value));
    return true;
}

void software::Cooler::safeStop() { store->setCoolerFlow(getId(), 0.0f); }
