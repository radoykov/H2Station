#pragma once
#include <string>
#include "commands.pb.h"

namespace ports {
    /**
     * @brief Outbound command port — core sends instructions to hardware.
     */
    class IHardwareActions {
    public:
        virtual ~IHardwareActions() = default;

        /** @brief Called from the engine and the safety thread, so it must be thread-safe. */
        virtual void sendData(const std::string &mqId, interface::commands::CommandEnvelope cmd) = 0;

        virtual bool getErrorACKFlag() const = 0;
    };
}
