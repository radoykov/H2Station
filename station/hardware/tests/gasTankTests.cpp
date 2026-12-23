#include <gtest/gtest.h>
#include <memory>
#include "outputGases/gasTank.h"

namespace {
    std::unique_ptr<hardwareConfig::GasTankStructure> tankConfig() {
        auto config = std::make_unique<hardwareConfig::GasTankStructure>();
        config->mqId = "h2_test";
        config->temperature = 20.0f;
        config->capacity = 100.0f; // kg
        config->pressure = 350.0f;
        config->max_pressure = 700.0f;
        config->outer_pressure_gain = 100.0f;
        config->temp_gain = 2.0f;
        config->temp_cooling_gain = 0.1f;
        return config;
    }

    constexpr int kOneHourMs = 3'600'000;
}

TEST(GasTankTest, StartsHalfFullAtConfiguredTemperatureWithClosedValve) {
    hardware::HydrogenTank tank(tankConfig());

    EXPECT_FLOAT_EQ(tank.getTemperature(), 20.0f);
    EXPECT_FLOAT_EQ(tank.getValve(), 0.0f);
    EXPECT_DOUBLE_EQ(tank.getInnerPressure(), 350.0);
    EXPECT_DOUBLE_EQ(tank.getOuterPressure(), 0.0);
    EXPECT_FALSE(tank.isRefueling());
}

TEST(GasTankTest, ClosedValveBuildsOnlyOuterPressure) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setIncomingFlow(2.0f);

    tank.update(kOneHourMs);

    EXPECT_NEAR(tank.getOuterPressure(), 200.0, 1e-6); // 2 g/s * 100
    EXPECT_DOUBLE_EQ(tank.getInnerPressure(), 350.0);
    EXPECT_FLOAT_EQ(tank.getTemperature(), 20.0f);
}

TEST(GasTankTest, OpeningTheValveReleasesTheOuterPressure) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setOuterPressure(500.0);
    tank.setIncomingFlow(2.0f);
    tank.setValve(1.0f);

    tank.update(kOneHourMs);

    EXPECT_NEAR(tank.getOuterPressure(), 0.0, 1e-6);
}

TEST(GasTankTest, FiftyKilogramsFillAHalfFullTank) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setIncomingFlow(50'000.0f / 3600.0f); // 50 kg/h in g/s
    tank.setValve(1.0f);

    tank.update(kOneHourMs);

    EXPECT_NEAR(tank.getInnerPressure(), 700.0, 0.01);
}

TEST(GasTankTest, HalfOpenValveSplitsTheFlow) {
    hardware::OxygenTank tank(tankConfig());
    tank.setIncomingFlow(2.0f);
    tank.setValve(0.5f);

    tank.update(kOneHourMs);

    EXPECT_NEAR(tank.getOuterPressure(), 100.0, 1e-6);
    EXPECT_NEAR(tank.getInnerPressure(), 350.0 + 3.6 * 7.0, 0.01); // 3.6 kg at 7 bar per kg
}

TEST(GasTankTest, FillingWarmsTheGasToALimit) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setIncomingFlow(1.0f);
    tank.setValve(1.0f);

    for (int i = 0; i < 100; ++i) tank.update(kOneHourMs);

    EXPECT_NEAR(tank.getTemperature(), 22.0f, 0.01f);
}

TEST(GasTankTest, RefuelingDrainsAndCoolsTheTank) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setRefuelingFlow(5.0f);
    ASSERT_TRUE(tank.isRefueling());

    tank.update(kOneHourMs);

    EXPECT_NEAR(tank.getInnerPressure(), 350.0 - 18.0 * 7.0, 0.01); // 18 kg drawn
    EXPECT_NEAR(tank.getTemperature(), 19.5f, 0.01f);
}

TEST(GasTankTest, RefuelingCannotDrawMoreThanTheTankHolds) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setRefuelingFlow(1000.0f);

    tank.update(kOneHourMs);
    tank.update(kOneHourMs);

    EXPECT_DOUBLE_EQ(tank.getInnerPressure(), 0.0);
    EXPECT_NEAR(tank.getTemperature(), 20.0f, 0.5f); // nothing flows out, so nothing cools
}

TEST(GasTankTest, NonPositiveRefuelingFlowStopsRefueling) {
    hardware::HydrogenTank tank(tankConfig());
    tank.setRefuelingFlow(0.5f);

    tank.setRefuelingFlow(-1.0f);

    EXPECT_FALSE(tank.isRefueling());
    EXPECT_FLOAT_EQ(tank.getRefuelingFlow(), 0.0f);
}
