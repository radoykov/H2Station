#pragma once
#include <memory>
#include "config/waterConfig.h"
#include "simulation/update.h"

namespace hardware {
    class Water : public simulation::UpdateObj{
    private:
        float flow;
        float temperature;
        float level;
        //config
        std::unique_ptr<hardwareConfig::WaterStructure> config;

        /**
        * @brief Calculates the current flow (Liters per second).
        */
        void calculateFlow(float cellCurrentDensity);

        void update() override;
    public:
        Water();
        ~Water() override;

        explicit Water(std::unique_ptr<hardwareConfig::WaterStructure> structure);

        float getLevel() const;

        float getTemperature() const;

        float getFlow() const;

    };
}
