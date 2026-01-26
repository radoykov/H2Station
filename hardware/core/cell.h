#pragma once
#include <vector>

#include "../../hal/icore.h"

namespace core {
    class Cell : public ICell {
    private:
        float voltage; // V
    public:
        Cell();

        float getVoltage() const override;

        /**
        * @brief Calculates the current voltage supply of the cell.
        * @param temperature Temperature of the stack(deg.C)
        * @param currentDensity Current density applied to the cell (A/cm2)
        *
        * @return void
        */
        void calculateVoltage(float temperature, float currentDensity);
    };

    class CellStack : public ICellStack {
    private:
        std::vector<Cell> cells;
        float temperature; // deg.C
        float cellCurrentDensity; // A/cm2
        float cellActiveArea; // cm2 only per stack
    public:
        CellStack();

        float getTemperature() const override;

        float getVoltage() const override;

        float getCurrent() const override;
        void setCurrent(float currentDencity) override;

    };

}