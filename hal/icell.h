#pragma once

namespace interface {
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
}
