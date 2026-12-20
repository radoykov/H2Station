#include <gtest/gtest.h>
#include <cmath>
#include "core/cell.h"

TEST(CellTest, IgnoresNonPositiveCurrentDensity) {
    hardware::Cell cell;

    cell.calculateVoltage(25.0f, 0.0f);

    EXPECT_FLOAT_EQ(cell.getVoltage(), 0.0f);
}

TEST(CellTest, MatchesPolarizationCurveAtReferenceTemperature) {
    hardware::Cell cell;

    cell.calculateVoltage(25.0f, 1.0f);

    // At 298.15 K and 1 A/cm2: 1.23 + 0.05 + 0.03 * ln(1) + 0.002
    EXPECT_NEAR(cell.getVoltage(), 1.282f, 1e-4f);
}

TEST(CellTest, VoltageDropsAsTemperatureRises) {
    hardware::Cell cold;
    hardware::Cell hot;

    cold.calculateVoltage(25.0f, 1.5f);
    hot.calculateVoltage(75.0f, 1.5f);

    EXPECT_LT(hot.getVoltage(), cold.getVoltage());
}
