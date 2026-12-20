#pragma once

namespace base {
    /**
    * @brief Anything whose state advances with simulated time.
    */
    class IUpdatable {
    public:
        virtual ~IUpdatable() = default;

        /**
         * @brief Advances the internal state by the given simulated time.
         */
        virtual void update(int elapsedMs) = 0;
    };
}
