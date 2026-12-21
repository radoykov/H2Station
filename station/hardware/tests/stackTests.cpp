#include <gtest/gtest.h>
#include <memory>
#include "core/stack.h"

namespace {
    std::unique_ptr<hardwareConfig::CellStackStructure> stackConfig() {
        auto config = std::make_unique<hardwareConfig::CellStackStructure>();
        config->mqId = "stack_test";
        config->cellCount = 3;
        config->cellActiveArea = 300;
        config->thermoneutralVoltage = 1.01f;
        config->thermalCapacitance = 5000.0f;
        config->thermalResistance = 0.10f;
        config->coolantTemperature = 20.0f;
        config->initial_temperature = 20.0f;
        config->min_operating_temperature = 50.0f;
        config->max_operating_temperature = 80.0f;
        return config;
    }

    constexpr int kOneHourMs = 3'600'000;
}

TEST(StackTest, IdleStackStaysAtCoolantTemperature) {
    hardware::CellStack stack(stackConfig());
    stack.setTemperature(20.0f);

    stack.update(kOneHourMs);

    EXPECT_FLOAT_EQ(stack.getTemperature(), 20.0f);
}

TEST(StackTest, LargeStepApproachesEquilibriumWithoutOvershoot) {
    hardware::CellStack stack(stackConfig());
    stack.setTemperature(20.0f);
    stack.setCurrentDensity(1.0f);

    stack.update(kOneHourMs);

    // Cell voltage at 20 deg C is 1.286 V, so Qgen = 300 A * (1.286 - 1.01) V * 3 cells = 248.4 W
    // and the equilibrium is 20 + 0.1 * 248.4 = 44.84 deg C; one hour is 7.2 time constants (R * C = 500 s)
    EXPECT_NEAR(stack.getTemperature(), 44.82f, 0.01f);
    EXPECT_LT(stack.getTemperature(), 44.84f);
}
