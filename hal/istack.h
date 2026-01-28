#pragma once
namespace interface {
    /**
     * @brief Interface for a stack containing cells.
     * With coresponding sensors
     */
    class ICellStack {
    public:
        virtual ~ICellStack() = default;

        /**
        * @brief Provides temperature
        */
        virtual float getTemperature() const = 0;

        /**
        * @brief Gives overall current
        */
        virtual float getCurrent() const = 0;

        /**
        * @brief Set current dencity
        */
        virtual void setCurrent(float currentDencity) = 0;

        /**
        * @brief Returns voltage measured
        */
        virtual float getVoltage() const = 0;

        /**
        * @brief Updates temperature value
        * @param sec Period of working with these parameters
        */
        virtual void updateTemperature(float sec) = 0;
    };
}
