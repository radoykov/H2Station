#pragma once
#include <memory>
#include <atomic>
#include "classes/station/station.h"

namespace core {
    /**
     * @brief Station control core — the center of the hexagon for engine logic.
     */
    class EngineCore {
    private:
        std::unique_ptr<software::Station> station;
        std::atomic<bool> stopRequested{false};

        void controlCoolers();

        //1.Decision-making of production
        //2.
        void controlStacks();

    public:
        EngineCore() = default;

        ~EngineCore() = default;

        explicit EngineCore(std::unique_ptr<software::Station> station);

        /**
         * @brief Blocking control loop — call from a dedicated thread.
         */
        void run();

        /** @brief Signal run() to exit cleanly from another thread. */
        void requestStop();
    };
}
