#pragma once
#include <string>

namespace ports {
    /**
     * @brief Read-only port for live sensor data.
     */
    template <typename T>
    class IMetrics {
    public:
        virtual ~IMetrics() = default;

        //Get coresponding structure
        virtual T get() const = 0;
    };
}
