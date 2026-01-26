#pragma once

namespace interface {
    class IFuelTank {
    public:
        virtual ~IFuelTank() = default;

        /**
        * @brief Returns water level in liters.
        */
        virtual float getLevel() const = 0;

        /**
        * @brief Returns water temperature in the tank.
        */
        virtual float getTemperature() const =0;

        /**
        * @brief Returns water flow to cell modules in liters per second.
        */
        virtual float getFlow() const =0;
    };
}
