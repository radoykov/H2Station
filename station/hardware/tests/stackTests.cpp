#include <gtest/gtest.h>
#include <memory>
#include "core/stack.h"

namespace {
    std::unique_ptr<hardwareConfig::CellStackStructure> stackConfig() {
        auto config = std::make_unique<hardwareConfig::CellStackStructure>();
        config->mqId = "stack_test";
        config->cellCount = 24;
        config->cellActiveArea = 740;
        config->thermoneutralVoltage = 1.48f;
        config->thermalCapacitance = 1'500'000.0f;
        config->passiveCooling = 100.0f;
        config->coolantCooling = 60.0f;
        config->initial_temperature = 20.0f;
        config->max_temperature = 150.0f;
        return config;
    }

    constexpr int kOneHourMs = 3'600'000;
    constexpr int kTenDaysMs = 240 * kOneHourMs;
}

TEST(StackTest, IdleStackStaysAtInitialTemperatureAndOpenCircuitVoltage) {
    hardware::CellStack stack(stackConfig());

    stack.update(kOneHourMs);

    EXPECT_FLOAT_EQ(stack.getTemperature(), 20.0f);
    EXPECT_NEAR(stack.getVoltage() / 24, 1.234f, 1e-3f); // the engine must not read a stopped stack as 0 V
}

TEST(StackTest, ReportsTheElectrodeAreaOfAllCells) {
    hardware::CellStack stack(stackConfig());

    EXPECT_FLOAT_EQ(stack.getElectrodeArea(), 24 * 740.0f);
}

TEST(StackTest, OverheatsAtFullLoadWithoutCooling) {
    hardware::CellStack stack(stackConfig());
    stack.setCurrentDensity(3.0f);

    stack.update(kOneHourMs);
    const float afterOneHour = stack.getTemperature();
    for (int i = 0; i < 24; ++i) stack.update(kOneHourMs);

    EXPECT_GT(afterOneHour, 30.0f);
    EXPECT_GT(stack.getTemperature(), 88.0f); // engine limit of stack 1: a cooling failure can be demonstrated
}

TEST(StackTest, LargeStepsNeverOvershootTheModelRange) {
    hardware::CellStack stack(stackConfig());
    stack.setCurrentDensity(3.0f);

    stack.update(kTenDaysMs);

    EXPECT_LE(stack.getTemperature(), 150.0f);
    EXPECT_GT(stack.getTemperature(), 20.0f);
}
