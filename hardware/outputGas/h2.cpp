#include "h2.h"

hardware::H2::H2() : pressure(30) {
}

hardware::H2::~H2() {
}

int hardware::H2::getPressure() const {
    return this->pressure;
}
