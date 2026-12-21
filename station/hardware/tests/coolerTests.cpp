#include <gtest/gtest.h>
#include <memory>
#include "cooler/cooler.h"

namespace {
    std::unique_ptr<hardwareConfig::CoolerStructure> coolerConfig() {
        auto config = std::make_unique<hardwareConfig::CoolerStructure>();
        config->mqId = "cooler_test";
        config->initial_temperature = 20.0f;
        config->stack_t_initial = 80.0f;
        config->min_operating_temperature = 20.0f;
        config->max_operating_temperature = 90.0f;
        config->k_exchange = 0.03f;
        config->k_cooling = 0.2f;
        return config;
    }

    // Weighted mean of stack (80) and ambient (20) temperature: (0.03 * 80 + 0.2 * 20) / 0.23
    constexpr float kEquilibrium = 27.826f;
    constexpr int kOneHourMs = 3'600'000;
}

TEST(CoolerTest, LargeStepSettlesAtEquilibriumWithoutOvershoot) {
    hardware::Cooler cooler(coolerConfig());
    cooler.setFlow(1.0f);

    // Explicit Euler would jump to the upper clamp here; the exact solution cannot overshoot
    cooler.update(kOneHourMs);

    EXPECT_NEAR(cooler.getTemperature(), kEquilibrium, 1e-3f);
}

TEST(CoolerTest, OneLargeStepMatchesManySmallSteps) {
    hardware::Cooler oneStep(coolerConfig());
    hardware::Cooler manySteps(coolerConfig());
    oneStep.setFlow(1.0f);
    manySteps.setFlow(1.0f);

    oneStep.update(10'000);
    for (int i = 0; i < 500; ++i) manySteps.update(20);

    EXPECT_NEAR(oneStep.getTemperature(), manySteps.getTemperature(), 1e-3f);
}
