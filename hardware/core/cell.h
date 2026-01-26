#pragma once
#include "../../hal/icell.h"

namespace hardware {
    class Cell : public interface::ICell {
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
}
