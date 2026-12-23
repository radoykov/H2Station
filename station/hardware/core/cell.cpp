#include "cell.h"
#include <cmath>

namespace {
    constexpr float kCelsiusToKelvin = 273.15f;
    constexpr float kReferenceTemperature = 298.15f; // K
    // Reversible voltage at the reference temperature and its linear temperature coefficient
    constexpr float kReversibleVoltage = 1.23f; // V
    constexpr float kReversibleVoltageSlope = 0.0008f; // V/K
}

float hardware::Cell::getVoltage() const {
    return voltage;
}

void hardware::Cell::calculateVoltage(float temperature, float currentDensity) {
    const float kelvin = temperature + kCelsiusToKelvin;
    const float reversibleVoltage = kReversibleVoltage - kReversibleVoltageSlope * (kelvin - kReferenceTemperature);
    // log() is undefined for non-positive current densities
    if (currentDensity <= 0.0f) {
        voltage = reversibleVoltage;
        return;
    }

    const float activationLoss = kActivationOffset + kTafelSlope * std::log(currentDensity);
    const float ohmicLoss = currentDensity * kOhmicResistance;

    voltage = reversibleVoltage + activationLoss + ohmicLoss;
}
