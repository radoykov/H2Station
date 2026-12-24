#include "o2.h"
#include <algorithm>

software::O2::O2(std::unique_ptr<softwareConfig::O2Struct> cfg, std::shared_ptr<store::IOxygenStore> st)
    : Base(std::move(cfg), std::move(st)) {
}

bool software::O2::startRefueling(float flow) {
    if (flow <= 0.0f) return false;
    store->startOxygenRefuel(getId(), flow);
    return true;
}

bool software::O2::stopRefueling() {
    store->stopOxygenRefuel(getId());
    return true;
}

bool software::O2::setValve(float pos) {
    if (pos >= props->min_valve_pos && pos <= props->max_valve_pos) {
        store->setOxygenValve(getId(), pos);
        return true;
    }
    return false;
}

softwareConfig::OxygenData software::O2::getData() const { return store->getOxygen(getId()); }

double software::O2::getOuterPressure() const { return getData().outerPressure; }
double software::O2::getInnerPressure() const { return getData().innerPressure; }
float software::O2::getTemperature() const { return getData().temperature; }
float software::O2::getValvePos() const { return getData().valvePos; }

// Fill fraction (0-1) from inner pressure, same gauge as the H2 tanks.
float software::O2::getFillFraction() const {
    if (props->max_inner_pressure <= 0.0f) return 0.0f;
    const auto fill = static_cast<float>(getInnerPressure()) / props->max_inner_pressure;
    return std::clamp(fill, 0.0f, 1.0f);
}

// Headroom (bar) before the inner pressure hits its safety maximum.
double software::O2::getPressureMarginBar() const {
    return props->max_inner_pressure - getInnerPressure();
}

bool software::O2::isOuterPressureSafe() const {
    return getOuterPressure() <= props->max_outer_pressure;
}

bool software::O2::isInnerPressureSafe() const {
    return getInnerPressure() <= props->max_inner_pressure;
}

bool software::O2::isTemperatureSafe() const {
    float t = getTemperature();
    return t >= props->min_temperature && t <= props->max_temperature;
}

software::ModuleType software::O2::type() const { return ModuleType::Oxygen; }

software::ModuleDescriptor software::O2::describe() const {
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

bool software::O2::setParameter(Param p, double value) {
    if (p != Param::Valve) return false;
    return setValve(static_cast<float>(value));
}

void software::O2::safeStop() { store->setOxygenValve(getId(), 0); }
