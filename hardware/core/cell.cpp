#include "cell.h"

using namespace core ;

Cell::Cell() : temperature(20), voltage(0), current(0) {
}

Cell::~Cell() {
}

float Cell::getTemperature() const {
    return this->temperature;
}

float Cell::getVoltage() const {
    return this->voltage;
}

float Cell::getCurrent() const {
    return this->current;
}
