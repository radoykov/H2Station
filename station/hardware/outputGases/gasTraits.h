#pragma once
#include "commands.pb.h"
#include "controller.pb.h"
#include "telemetry.pb.h"

namespace hardware {
    /*
     * Everything that differs between the hydrogen and the oxygen output tank:
     * the protobuf messages on each queue, the display name and the field that
     * carries the incoming gas flow from the controller.
     */

    struct HydrogenTraits {
        using TelemetryMsg = interface::telemetry::Hydrogen;
        using CommandMsg = interface::commands::Hydrogen;
        using SyncOutMsg = interface::controller::HydrogenDataIn;
        using SyncInMsg = interface::controller::HydrogenDataOut;

        static constexpr const char *displayName = "Hydrogen tank";

        static float incomingFlow(const SyncInMsg &input) { return input.incomingflowh2(); }
    };

    struct OxygenTraits {
        using TelemetryMsg = interface::telemetry::Oxygen;
        using CommandMsg = interface::commands::Oxygen;
        using SyncOutMsg = interface::controller::OxygenDataIn;
        using SyncInMsg = interface::controller::OxygenDataOut;

        static constexpr const char *displayName = "Oxygen tank";

        static float incomingFlow(const SyncInMsg &input) { return input.incomingflowo2(); }
    };
}
