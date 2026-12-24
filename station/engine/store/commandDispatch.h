#pragma once
#include <string>
#include <memory>
#include "ports/iHardwareActions.h"

namespace store {
    /**
     * @brief Builds command envelopes and sends them through the action port.
     *        One method per hardware command; the port serializes the sending.
     */
    class CommandDispatch {
    private:
        std::unique_ptr<ports::IHardwareActions> actionsComn;

        // ZMQ sockets are not thread-safe; serializes command sends (EngineCore + SafetyMonitor threads).

    public:
        explicit CommandDispatch(std::unique_ptr<ports::IHardwareActions> actions);

        void setCoolerFlow(const std::string &moduleId, float flow);

        void setWaterTankFlow(const std::string &moduleId, float flow);

        void setStackCurrentDensity(const std::string &moduleId, float density);

        void setHydrogenValve(const std::string &moduleId, float pos);

        void setOxygenValve(const std::string &moduleId, float pos);

        void startHydrogenRefuel(const std::string &moduleId, float flow);

        void stopHydrogenRefuel(const std::string &moduleId);

        void startOxygenRefuel(const std::string &moduleId, float flow);

        void stopOxygenRefuel(const std::string &moduleId);
    };
}
