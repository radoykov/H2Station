#pragma once

class Cell {
private:
    ICell *cell;
public:
    EngineCell() {
        cell = new core::Cell();
    }
};
float CellStack::getPower() const {
    return this->voltage * this->getCurrent();
}
