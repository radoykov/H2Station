#pragma once
#include <atomic>
#include "classes/station/station.h"

namespace core {
    /**
     * @brief Continues running safety monitor, checking the data.
     * Main goal is to support whole sistem for maximum working period.
     */
    class SafetyMonitor {
    private:
        software::Station station;

        std::atomic<bool> stopRequested{false};

        void checkStacks();

        void checkWaterTanks();

        void checkCoolers();

        void checkH2Tanks();

        void checkO2Tanks();

    public:
        SafetyMonitor() = default;

        ~SafetyMonitor() = default;

        explicit SafetyMonitor(const software::Station &station);

        /**
         * @brief Blocking monitor loop — call from a dedicated thread.
         *        Checks every device every 100 ms.
         */
        void run();

        /** @brief Signal run() to exit cleanly from another thread. */
        void requestStop();
    };
}
