#include "h2.h"

software::H2::H2(std::unique_ptr<softwareConfig::H2Struct> cfg, std::shared_ptr<store::IHydrogenStore> st)
    : Base(std::move(cfg), std::move(st)) {
}
// Setters
bool software::H2::startRefueling() {
    store->startHydrogenRefuel(getId());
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
// Getters
softwareConfig::HydrogenData software::H2::getData() const { return store->getHydrogen(getId()); }

double software::H2::getOuterPressure() const { return getData().outerPressure; }
double software::H2::getInnerPressure() const { return getData().innerPressure; }
float software::H2::getTemperature() const { return getData().temperature; }
float software::H2::getValvePos() const { return getData().valvePos; }

bool software::H2::isOuterPressureSafe() const {
    double p = getOuterPressure();
    return p >= props->min_outer_pressure && p <= props->max_outer_pressure;
}
// Safety checks
bool software::H2::isInnerPressureSafe() const {
    double p = getInnerPressure();
    return p >= props->min_inner_pressure && p <= props->max_inner_pressure;
}

bool software::H2::isTemperatureSafe() const {
    float t = getTemperature();
    return t >= props->min_temperature && t <= props->max_temperature;
}
