#include "h2.h"
#include <algorithm>

software::H2::H2(std::unique_ptr<softwareConfig::H2Struct> cfg, std::shared_ptr<store::IHydrogenStore> st)
    : Base(std::move(cfg), std::move(st)) {
}

bool software::H2::startRefueling(float flow) {
    if (flow <= 0.0f) return false;
    store->startHydrogenRefuel(getId(), flow);
    return true;
}

bool software::H2::stopRefueling() {
    store->stopHydrogenRefuel(getId());
    return true;
}

bool software::H2::setValve(float pos) {
    if (pos >= props->min_valve_pos && pos <= props->max_valve_pos) {
        store->setHydrogenValve(getId(), pos);
        return true;
    }
    return false;
}

softwareConfig::HydrogenData software::H2::getData() const { return store->getHydrogen(getId()); }

double software::H2::getOuterPressure() const { return getData().outerPressure; }
double software::H2::getInnerPressure() const { return getData().innerPressure; }
float software::H2::getTemperature() const { return getData().temperature; }
float software::H2::getValvePos() const { return getData().valvePos; }

// Fill fraction (0-1) from inner pressure
float software::H2::getFillFraction() const {
    if (props->max_inner_pressure <= 0.0f) return 0.0f;
    const auto fill = static_cast<float>(getInnerPressure()) / props->max_inner_pressure;
    return std::clamp(fill, 0.0f, 1.0f);
}

// Headroom (bar) before the inner pressure hits its safety maximum.
double software::H2::getPressureMarginBar() const {
    return props->max_inner_pressure - getInnerPressure();
}

bool software::H2::isOuterPressureSafe() const {
    return getOuterPressure() <= props->max_outer_pressure;
}

bool software::H2::isInnerPressureSafe() const {
    return getInnerPressure() <= props->max_inner_pressure;
}

bool software::H2::isTemperatureSafe() const {
    float t = getTemperature();
    return t >= props->min_temperature && t <= props->max_temperature;
}

software::ModuleType software::H2::type() const { return ModuleType::Hydrogen; }

software::ModuleDescriptor software::H2::describe() const {
    ModuleDescriptor d{segmentOf(type()), getId(), getName(), configJson(), {}};
    d.gauges = {
        {"outer_pressure", getOuterPressure()},
        {"inner_pressure", getInnerPressure()},
        {"temperature", getTemperature()},
        {"valve_pos", getValvePos()},
        {"fill_fraction", getFillFraction()},
        {"pressure_margin_bar", getPressureMarginBar()},
    };
    return d;
}

bool software::H2::setParameter(Param p, double value) {
    if (p != Param::Valve) return false;
    return setValve(static_cast<float>(value));
}

void software::H2::safeStop() { store->setHydrogenValve(getId(), 0); }
