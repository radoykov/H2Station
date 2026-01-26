#include "cell.h"
#include <cmath>

//Cell implementation
hardware::Cell::Cell() : voltage(0.0f) {
}

float hardware::Cell::getVoltage() const {
    return this->voltage;
}

void hardware::Cell::calculateVoltage(float temperature, float currentDensity) {
    // Convert units
    float T = temperature + 273.15f; // K

    // Reversible voltage (simple linear approx)
    float Erev = 1.23f - 0.0008f * (T - 298.15f);

    // Lumped parameters
    float a = 0.05f; // V
    float b = 0.03f; // V
    float R = 0.002f; // oms.m2

    // Compute voltage
    float eta_act = a + b * logf(currentDensity);
    float eta_ohm = currentDensity * R;

    voltage = Erev + eta_act + eta_ohm;
}