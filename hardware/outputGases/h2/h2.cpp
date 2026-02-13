#include "./h2.h"

hardware::H2Tank::H2Tank() : pressure(30) {
}

hardware::H2Tank::H2Tank(std::unique_ptr<hardwareConfig::H2Structure> config) : pressure(30) {
    this->config = std::move(config);
}

hardware::H2Tank::~H2Tank() {
}

int hardware::H2Tank::getPressure() const {
    return this->pressure;
}

void hardware::H2Tank::update() {
}

// void hardware::Water::calculateFlow(float cellCurrentDensity) {
//     int F = 96485; // C/mol
//     float molarVolume = 22.4; //gases
//     flow = (cellCurrentDensity * config->cellActiveArea / (2 * F)) * molarVolume; // Liters/s
// }
