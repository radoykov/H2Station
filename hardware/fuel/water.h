#pragma once
#include <memory>
#include "config/waterConfig.h"

namespace hardware {
    class Water {
    private:
        float flow;
        float temperature;
        float level;
        //config
        std::unique_ptr<hardwareConfig::WaterStructure> config;

    public:
        Water();

        explicit Water(std::unique_ptr<hardwareConfig::WaterStructure> structure);

        float getLevel() const;

        float getTemperature() const;

        float getFlow() const;

        /**
        * @brief Calculates the current flow (Liters per second).
        */
        void calculateFlow(float cellCurrentDensity);
    };
}
