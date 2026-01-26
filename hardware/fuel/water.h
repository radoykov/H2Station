#pragma once
#include "../hal/ifuel.h"

namespace hardware {
    class Water : public interface::IFuelTank {
    private:
        float temperature;
        float level;
        float flow;

    public:
        Water();

        float getLevel() const override;

        float getTemperature() const override;

        float getFlow() const override;

        /**
        * @brief Calculates the current flow (Liters per second).
        */
        void calculateFlow();
    };
}
