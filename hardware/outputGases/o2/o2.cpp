#include "o2.h"

hardware::O2Tank::O2Tank() {
}

hardware::O2Tank::O2Tank(std::unique_ptr<hardwareConfig::O2Structure> config) {
    this->config = std::move(config);
}

hardware::O2Tank::~O2Tank() {
}

void hardware::O2Tank::update() {
}
