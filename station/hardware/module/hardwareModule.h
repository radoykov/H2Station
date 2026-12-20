#pragma once
#include <memory>
#include "messageQueues/commands.h"
#include "messageQueues/synchronizer.h"
#include "messageQueues/telemetry.h"
#include "module/iUpdatable.h"

namespace base {
    /**
    * @brief Base class of every simulated hardware module.
    *
    * Owns the three message queues of a module and routes their traffic to the
    * hooks implemented by the concrete module:
    *  - telemetry:   periodic snapshots published to the engine
    *  - commands:    set-points received from the engine
    *  - synchronizer: physical quantities exchanged with the controller on each clock
    *
    * @tparam Config      Configuration loaded from JSON (must expose mqId)
    * @tparam TelemetryMsg Message published to the engine
    * @tparam CommandMsg  Command received from the engine
    * @tparam SyncOutMsg  Message sent to the controller
    * @tparam SyncInMsg   Message received from the controller
    */
    template<typename Config, typename TelemetryMsg, typename CommandMsg, typename SyncOutMsg, typename SyncInMsg>
    class HardwareModule : public IUpdatable, private messageQueues::ITelemetry<TelemetryMsg> {
    protected:
        std::unique_ptr<Config> config;

        TelemetryMsg makeTelemetry() const override = 0;

        virtual void applyCommand(const CommandMsg &command) = 0;

        virtual SyncOutMsg makeSyncOutput() const = 0;

        virtual void applySyncInput(const SyncInMsg &input) = 0;

    public:
        messageQueues::Telemetry<TelemetryMsg> telemetry;
        messageQueues::Synchronizer<SyncOutMsg, SyncInMsg> sync;
        messageQueues::Commands<CommandMsg> commands;

        explicit HardwareModule(std::unique_ptr<Config> configParam)
            : config(std::move(configParam)),
              telemetry(config->mqId, this),
              sync(config->mqId,
                   [this](int elapsedMs) { update(elapsedMs); },
                   [this] { return makeSyncOutput(); },
                   [this](const SyncInMsg &input) { applySyncInput(input); }),
              commands(config->mqId, [this](const CommandMsg &command) { applyCommand(command); }) {
        }

        // The queues keep pointers back to this object, so it must stay where it was built
        HardwareModule(const HardwareModule &) = delete;
        HardwareModule &operator=(const HardwareModule &) = delete;

        const Config &getConfig() const { return *config; }
    };
}
