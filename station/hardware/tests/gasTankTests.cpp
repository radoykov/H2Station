#include <gtest/gtest.h>
#include <memory>
#include "outputGases/gasTank.h"

namespace {
    std::unique_ptr<hardwareConfig::GasTankStructure> tankConfig() {
        auto config = std::make_unique<hardwareConfig::GasTankStructure>();
        config->mqId = "h2_test";
        config->temperature = 20.0f;
        config->capacity = 100.0f;
        config->max_outer_pressure = 700;
        config->temp_gain = 0.01f;
        config->outer_pressure_gain = 10.0;
        config->inner_pressure_gain = 1000.0;
        config->k_loose = 0.0;
        config->temp_cooling_gain = 0.05f;
        return config;
    }

    constexpr int kOneSecondMs = 1000;
}

TEST(GasTankTest, StartsAtConfiguredTemperatureWithClosedValve) {
    hardware::HydrogenTank tank(tankConfig());

    EXPECT_FLOAT_EQ(tank.getTemperature(), 20.0f);
    EXPECT_FLOAT_EQ(tank.getValve(), 0.0f);
    EXPECT_DOUBLE_EQ(tank.getInnerPressure(), 0.0);
    EXPECT_DOUBLE_EQ(tank.getOuterPressure(), 0.0);
    EXPECT_FALSE(tank.isRefueling());
}

TEST(GasTankTest, ClosedValveBuildsOnlyOuterPressure) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setIncomingFlow(2.0f);

    tank.update(kOneSecondMs);

    EXPECT_DOUBLE_EQ(tank.getOuterPressure(), 20.0); // 2 * 10 * 1s
    EXPECT_DOUBLE_EQ(tank.getInnerPressure(), 0.0);
    EXPECT_FLOAT_EQ(tank.getTemperature(), 20.0f);
}

TEST(GasTankTest, OpenValveFillsTheTankAndWarmsIt) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setIncomingFlow(2.0f);
    tank.setValve(1.0f);

    tank.update(kOneSecondMs);

    EXPECT_DOUBLE_EQ(tank.getOuterPressure(), 0.0);
    EXPECT_DOUBLE_EQ(tank.getInnerPressure(), 20.0); // 2 * 1000 * 1s / 100
    EXPECT_FLOAT_EQ(tank.getTemperature(), 20.02f);
}

TEST(GasTankTest, HalfOpenValveSplitsTheFlow) {
    hardware::OxygenTank tank(tankConfig());
    tank.setIncomingFlow(2.0f);
    tank.setValve(0.5f);

    tank.update(kOneSecondMs);

    EXPECT_DOUBLE_EQ(tank.getOuterPressure(), 10.0);
    EXPECT_DOUBLE_EQ(tank.getInnerPressure(), 10.0);
}

TEST(GasTankTest, OuterPressureIsClampedToConfiguredRange) {
    auto config = tankConfig();
    config->k_loose = 5.0;
    hardware::HydrogenTank tank(std::move(config));

    tank.setOuterPressure(699.0);
    tank.setIncomingFlow(100.0f);
    tank.update(kOneSecondMs);
    EXPECT_DOUBLE_EQ(tank.getOuterPressure(), 700.0);

    tank.setIncomingFlow(0.0f);
    tank.setOuterPressure(1.0);
    tank.update(kOneSecondMs);
    EXPECT_DOUBLE_EQ(tank.getOuterPressure(), 0.0);
}

TEST(GasTankTest, RefuelingDrainsAndCoolsTheTank) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setInnerPressure(500.0);
    tank.setRefuelingFlow(0.1f);
    ASSERT_TRUE(tank.isRefueling());

    tank.update(kOneSecondMs);

    EXPECT_NEAR(tank.getInnerPressure(), 400.0, 1e-3); // 0.1 * 1000 * 1s
    EXPECT_FLOAT_EQ(tank.getTemperature(), 19.995f);
}

TEST(GasTankTest, NonPositiveRefuelingFlowStopsRefueling) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setRefuelingFlow(0.5f);

    tank.setRefuelingFlow(-1.0f);

    EXPECT_FALSE(tank.isRefueling());
    EXPECT_FLOAT_EQ(tank.getRefuelingFlow(), 0.0f);
}
