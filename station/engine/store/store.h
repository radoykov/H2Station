#pragma once
#include <string>
#include "moduleStores.h"
#include "telemetryCache.h"
#include "commandDispatch.h"

namespace store {
    /**
     * @brief Facade over the hardware-facing stores: TelemetryCache aggregates
     *        incoming sensor data, CommandDispatch serializes outgoing commands.
     *        Implements the per-module store interfaces by delegation.
     */
    class Store : public IWaterTankStore,
                  public ICoolerStore,
                  public IStackStore,
                  public IHydrogenStore,
                  public IOxygenStore {
    private:
        TelemetryCache telemetry;
        CommandDispatch commands;

    public:
        explicit Store(std::unique_ptr<ports::IHardwareMetrics> metrics, std::unique_ptr<ports::IHardwareActions> actions);

        ~Store() override = default;

        void run();

        void stop();

        ModuleLink getLink(const std::string &moduleId) const override;

        softwareConfig::CoolerData getCooler(const std::string &moduleId) const override;

        softwareConfig::FuelData getFuelTank(const std::string &moduleId) const override;

        softwareConfig::StackData getStack(const std::string &moduleId) const override;

        softwareConfig::HydrogenData getHydrogen(const std::string &moduleId) const override;

        softwareConfig::OxygenData getOxygen(const std::string &moduleId) const override;

        void setCoolerFlow(const std::string &moduleId, float flow) override;

        void setWaterTankFlow(const std::string &moduleId, float flow) override;

        void setStackCurrentDensity(const std::string &moduleId, float density) override;

        void setHydrogenValve(const std::string &moduleId, float pos) override;

        void setOxygenValve(const std::string &moduleId, float pos) override;

        void startHydrogenRefuel(const std::string &moduleId, float flow) override;

        void stopHydrogenRefuel(const std::string &moduleId) override;

        void startOxygenRefuel(const std::string &moduleId, float flow) override;

        void stopOxygenRefuel(const std::string &moduleId) override;
    };
}
