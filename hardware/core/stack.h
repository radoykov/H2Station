#pragma once
#include <string>
#include <vector>
#include "./cell.h"
#include "../../hal/istack.h"

namespace hardware {
    class CellStack : public interface::ICellStack {
    private:
        std::string name;
        std::vector<Cell> cells;
        float temperature; // deg.C
        float cellCurrentDensity; // A/cm2
        float cellActiveArea; // cm2 only per stack
    public:
        CellStack();

        /**
        * @param name The name/id of the class
        * @param cellActiveArea Active area of cell
        * @param cellsCount Count of cells in the stack
        *
        * @return void
        */
        CellStack(const std::string &name, float cellActiveArea, int cellsCount);

        float getTemperature() const override;

        float getVoltage() const override;

        float getCurrent() const override;

        void setCurrent(float currentDencity) override;
    };
}
