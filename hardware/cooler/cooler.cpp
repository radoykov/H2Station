#include "cooler.h"

hardware::Cooler::Cooler() : isActive(false), temperature(20) {
}

hardware::Cooler::Cooler(std::unique_ptr<hardwareConfig::CoolerStructure> config) : isActive(false), temperature(20) {
    this->config = std::move(config);
}

hardware::Cooler::~Cooler() {
}

bool hardware::Cooler::getStatus() const {
    return isActive;
}

void hardware::Cooler::setStatus(bool state) {
    this->isActive = state;
}
void hardware::Cooler::update() {

}