#include "water.h"

software::Water::Water(std::unique_ptr<softwareConfig::WaterStruct> cfg, std::shared_ptr<store::IWaterTankStore> st)
    : Base(std::move(cfg), std::move(st)) {
}

// Setters
bool software::Water::setWaterFlow(float value) {
    if (value >= props->min_flow && value <= props->max_flow) {
        store->setWaterTankFlow(getId(), value);
        return true;
    }
    return false;
}

// Getters
softwareConfig::FuelData software::Water::getData() const { return store->getFuelTank(getId()); }

float software::Water::getLevel() const { return getData().level; }
float software::Water::getTemperature() const { return getData().temperature; }
float software::Water::getFlow() const { return getData().flow; }
float software::Water::getPressure() const { return getData().pressure; }

// Safety checks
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
