#include "stack.h"

software::Stack::Stack(std::unique_ptr<softwareConfig::StackStruct> cfg, std::shared_ptr<store::IStackStore> st)
    : Base(std::move(cfg), std::move(st)) {
}

// Setters
bool software::Stack::setCurrentDensity(float value) {
    if (value >= props->min_current_density && value <= props->max_current_density) {
        store->setStackCurrentDensity(getId(), value);
        return true;
    }
    return false;
}

// Getters
softwareConfig::StackData software::Stack::getData() const { return store->getStack(getId()); }

float software::Stack::getTemperature() const { return getData().temperature; }
float software::Stack::getCurrentDensity() const { return getData().currentDensity; }
float software::Stack::getCurrent() const { return getData().current; }
float software::Stack::getVoltage() const { return getData().voltage; }

// Safety checks
bool software::Stack::isTemperatureSafe() const {
    float t = getTemperature();
    return t >= props->min_temperature && t <= props->max_temperature;
}

bool software::Stack::isTemperatureIdeal() const {
    float t = getTemperature();
    return t >= props->min_operating_temperature && t <= props->max_operating_temperature;
}

bool software::Stack::isCurrentDensitySafe() const {
    float c = getCurrentDensity();
    return c >= props->min_current_density && c <= props->max_current_density;
}

bool software::Stack::isVoltageSafe() const {
    float v = getVoltage();
    return v >= props->min_voltage && v <= props->max_voltage;
}
