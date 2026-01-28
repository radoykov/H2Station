#pragma once

namespace hardware {
    class Cell {
    private:
        float voltage; // V
    public:
        Cell();

        float getVoltage() const;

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
