#pragma once
//Engine interfaces

/**
 * @brief Interface for a generic PEM cell.
 */
class ICell {
public:
    virtual ~ICell() = default;

    /**
     * @brief Getter for voltage measured on one cell.
     */
    virtual float getVoltage() const = 0;
};

/**
 * @brief Interface for a stack containing cells.
 * With coresponding sensors
 */
class ICellStack {
public:
    virtual ~ICellStack() = default;

    /**
     * @brief Provides temperature of the stack.
     */
    virtual float getTemperature() const = 0;

    /**
   * @brief Gives overall current.
   */
    virtual float getCurrent() const = 0;
    virtual void setCurrent(float currentDencity) = 0;

    /**
   * @brief Returns voltage measured on the stack.
   */
    virtual float getVoltage() const = 0;
};
