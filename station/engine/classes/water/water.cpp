#include "water.h"
#include <algorithm>

software::Water::Water(std::unique_ptr<softwareConfig::WaterStruct> cfg, std::shared_ptr<store::IWaterTankStore> st)
    : Base(std::move(cfg), std::move(st)) {
}

bool software::Water::setWaterFlow(float value) {
    if (value >= props->min_flow && value <= props->max_flow) {
        store->setWaterTankFlow(getId(), value);
        return true;
    }
    return false;
}

softwareConfig::FuelData software::Water::getData() const { return store->getFuelTank(getId()); }

float software::Water::getLevel() const { return getData().level; }
float software::Water::getTemperature() const { return getData().temperature; }
float software::Water::getFlow() const { return getData().flow; }
float software::Water::getPressure() const { return getData().pressure; }

// Fraction (0-1) of the maximum feed flow in use.
float software::Water::getFlowUtilization() const {
    if (props->max_flow <= 0.0f) return 0.0f;
    return std::clamp(getFlow() / props->max_flow, 0.0f, 1.0f);
}

// Level above the safety minimum; negative means the tank is running dry.
float software::Water::getLevelMargin() const {
    return getLevel() - props->min_level;
}

float software::Water::getMinFlow() const { return props->min_flow; }
float software::Water::getMaxFlow() const { return props->max_flow; }

bool software::Water::isLevelSafe() const {
    return getLevel() >= props->min_level;
}

bool software::Water::isTemperatureSafe() const {
    float t = getTemperature();
    return t >= props->min_temperature && t <= props->max_temperature;
}

bool software::Water::isPressureSafe() const {
    float p = getPressure();
    return p >= props->min_pressure && p <= props->max_pressure;
}

bool software::Water::isTemperatureIdeal() const {
    float t = getTemperature();
    return t >= props->ideal_temperature_min && t <= props->ideal_temperature_max;
}

software::ModuleType software::Water::type() const { return ModuleType::Water; }

software::ModuleDescriptor software::Water::describe() const {
    ModuleDescriptor d{segmentOf(type()), getId(), getName(), configJson(), {}};
    d.gauges = {
        {"level", getLevel()},
        {"temperature", getTemperature()},
        {"flow", getFlow()},
        {"pressure", getPressure()},
        {"flow_utilization", getFlowUtilization()},
        {"level_margin", getLevelMargin()},
    };
    return d;
}

bool software::Water::setParameter(Param p, double value) {
    if (p != Param::Flow) return false;
    return setWaterFlow(static_cast<float>(value));
}

// Force the feed shut regardless of the configured min flow.
void software::Water::safeStop() { store->setWaterTankFlow(getId(), 0.0f); }
