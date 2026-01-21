#include "powerSupply.h"

using namespace power;

PowerSupply::PowerSupply() : AC(0), DC(0) {
}

PowerSupply::~PowerSupply() {
}

float PowerSupply::getACCurrent() const {
    return this->AC;
}

float PowerSupply::getDCCurrent() const {
    return this->DC;
}
