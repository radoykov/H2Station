#include "powerSupply.h"

hardware::PowerSupply::PowerSupply() : AC(0), DC(0) {
}

hardware::PowerSupply::~PowerSupply() {
}

float hardware::PowerSupply::getACCurrent() const {
    return this->AC;
}

float hardware::PowerSupply::getDCCurrent() const {
    return this->DC;
}
