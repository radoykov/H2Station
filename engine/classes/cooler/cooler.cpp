#include "cooler.h"

software::Cooler::Cooler(std::unique_ptr<softwareConfig::CoolerStruct> cfg, std::shared_ptr<store::ICoolerStore> st)
    : Base(std::move(cfg), std::move(st)) {
}

// Setters
void software::Cooler::setFluidFlow(float value) { store->setCoolerFlow(getId(), value); }

// Getters
softwareConfig::CoolerData software::Cooler::getData() const { return store->getCooler(getId()); }

float software::Cooler::getTemperature() const { return getData().temperature; }
float software::Cooler::getFlow() const { return getData().flow; }

// Safety checks
bool software::Cooler::isTemperatureSafe() const {
    float t = getTemperature();
    return t >= props->min_temperature && t <= props->max_temperature;
}
