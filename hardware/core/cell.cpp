#include "cell.h"
#include <cmath>
using namespace core ;
//Cell implementation
Cell::Cell() : voltage(0.0f) {
}

float Cell::getVoltage() const {
    return this->voltage;
}

void Cell::calculateVoltage(float temperature, float currentDensity) {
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

//CellStack implementation
CellStack::CellStack() : cellCurrentDensity(0) {
    this->cells.reserve(5);
    temperature = 80;

    //get from sepcificatoin File!
    this->cellActiveArea = 300; //cellActiveArea;
    for (int i = 0; i < 5; i++) {
        //cellsCount; i++) {
        cells.push_back(Cell());
    }
}

float CellStack::getTemperature() const {
    return this->temperature;
}

float CellStack::getVoltage() const {
    float sum = 0.0f;
    for (auto cell: cells) {
        cell.calculateVoltage(temperature, cellCurrentDensity);
        sum += cell.getVoltage();
    }
    return sum;
}

float CellStack::getCurrent() const {
    return this->cellCurrentDensity * this->cellActiveArea;
}

void CellStack::setCurrent(float currentDencity) {
    this->cellCurrentDensity = currentDencity;
}
