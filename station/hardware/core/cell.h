#pragma once

namespace hardware {
    /**
     * @brief Single electrolysis cell with a simple polarization-curve model.
     */
    class Cell {
    private:
        // Tafel coefficients of the activation overpotential: a + b * ln(j)
        static constexpr float kActivationOffset = 0.05f; // V
        static constexpr float kTafelSlope = 0.03f; // V
        // Area-specific ohmic resistance, typical for a PEM cell
        static constexpr float kOhmicResistance = 0.20f; // ohm.cm2

        float voltage = 0.0f; // V

    public:
        float getVoltage() const;

        /**
        * @brief Recalculates the cell voltage for the given operating point.
        * @param temperature Stack temperature (deg C)
        * @param currentDensity Current density through the cell (A/cm2); without current the
        * cell rests at its open-circuit voltage
        */
        void calculateVoltage(float temperature, float currentDensity);
    };
}
