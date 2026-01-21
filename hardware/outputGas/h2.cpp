#include "h2.h"

using namespace outputGases;

H2::H2() : pressure(30) {
}

H2::~H2() {
}

int H2::getPressure() const {
    return this->pressure;
}
