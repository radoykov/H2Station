#pragma once
#include "./ifuel.h"
#include <memory>
#include "./config/water.h"

namespace hardware {
    class Water : public interface::IFuelTank {
    private:
        float flow;
        float temperature;
        float level;
        //config
        std::unique_ptr<hardwareConfig::WaterStructure> config;

    public:
        Water();

        explicit Water(std::unique_ptr<hardwareConfig::WaterStructure> structure);

        float getLevel() const override;

        float getTemperature() const override;

        float getFlow() const override;

        /**
        * @brief Calculates the current flow (Liters per second).
        */
        void calculateFlow(float cellCurrentDensity);
    };
}
