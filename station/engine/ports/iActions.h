#pragma once
#include <string>
#include "commands.pb.h"

namespace ports {
    /**
     * @brief Outbound command port — core sends instructions to hardware.
     */
    class IAction {
    public:
        virtual ~IAction() = default;

        virtual void sendData(const std::string &mqId, interface::commands::CommandEnvelope cmd) = 0;

        virtual bool getErrorACKFlag() const = 0;

        virtual std::string getEmergencyMsg() = 0;
    };
}
