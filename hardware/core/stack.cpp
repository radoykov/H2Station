#include "stack.h"

hardware::CellStack::CellStack() : temperature(0), cellCurrentDensity(0), cellActiveArea(0) {
}

hardware::CellStack::CellStack(const std::string &name, float cellActiveArea, int cellsCount) : cellCurrentDensity(0) {
    this->cells.reserve(cellsCount);
    temperature = 80;
    this->cellActiveArea = cellActiveArea;
    this->name = name;

    for (int i = 0; i < cellsCount; i++) {
        cells.push_back(Cell());
    }
}

float hardware::CellStack::getTemperature() const {
    return this->temperature;
}

float hardware::CellStack::getVoltage() const {
    float sum = 0.0f;
    for (auto cell: cells) {
        cell.calculateVoltage(temperature, cellCurrentDensity);
        sum += cell.getVoltage();
    }
    return sum;
}

float hardware::CellStack::getCurrent() const {
    return this->cellCurrentDensity * this->cellActiveArea;
}

void hardware::CellStack::setCurrent(float currentDencity) {
    this->cellCurrentDensity = currentDencity;
}
