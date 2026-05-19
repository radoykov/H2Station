#include "o2.h"

software::O2::O2(std::unique_ptr<softwareConfig::O2Struct> cfg, std::shared_ptr<store::IOxygenStore> st)
    : Base(std::move(cfg), std::move(st)) {
}

// Setters
bool software::O2::startRefueling() {
    store->startOxygenRefuel(getId());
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

// Getters
softwareConfig::OxygenData software::O2::getData() const { return store->getOxygen(getId()); }

double software::O2::getOuterPressure() const { return getData().outerPressure; }
double software::O2::getInnerPressure() const { return getData().innerPressure; }
float software::O2::getTemperature() const { return getData().temperature; }
float software::O2::getValvePos() const { return getData().valvePos; }

// Safety checks
bool software::O2::isOuterPressureSafe() const {
    double p = getOuterPressure();
    return p >= props->min_outer_pressure && p <= props->max_outer_pressure;
}

bool software::O2::isInnerPressureSafe() const {
    double p = getInnerPressure();
    return p >= props->min_inner_pressure && p <= props->max_inner_pressure;
}

bool software::O2::isTemperatureSafe() const {
    float t = getTemperature();
    return t >= props->min_temperature && t <= props->max_temperature;
}
