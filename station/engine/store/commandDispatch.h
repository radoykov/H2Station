#pragma once
#include <string>
#include <memory>
#include <mutex>
#include "ports/iActions.h"

namespace store {
    /**
     * @brief Builds command envelopes and sends them through the action port.
     *        One method per hardware command, all serialized on one mutex.
     */
    class CommandDispatch {
    private:
        std::unique_ptr<ports::IAction> actionsComn;

        // ZMQ sockets are not thread-safe; serializes command sends (EngineCore + SafetyMonitor threads).
        std::mutex commandMtx;

    public:
        CommandDispatch() = default;

        explicit CommandDispatch(std::unique_ptr<ports::IAction> actions);

        void setCoolerFlow(const std::string &moduleId, float flow);

        void setWaterTankFlow(const std::string &moduleId, float flow);

        void setStackCurrentDensity(const std::string &moduleId, float density);

        void setHydrogenValve(const std::string &moduleId, float pos);

        void setOxygenValve(const std::string &moduleId, float pos);

        void startHydrogenRefuel(const std::string &moduleId);

        void stopHydrogenRefuel(const std::string &moduleId);

        void startOxygenRefuel(const std::string &moduleId);

        void stopOxygenRefuel(const std::string &moduleId);
    };
}
