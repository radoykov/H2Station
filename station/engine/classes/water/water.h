#pragma once
#include <memory>
#include "classes/base/base.h"
#include "config/waterConfig.h"

namespace software {
    class Water : public Base<softwareConfig::WaterStruct, store::IWaterTankStore> {
    public:
        Water() = default;

        ~Water() override = default;

        Water(std::unique_ptr<softwareConfig::WaterStruct> cfg, std::shared_ptr<store::IWaterTankStore> st);

        // Commands
        bool setWaterFlow(float value);

        // Telemetry snapshot
        softwareConfig::FuelData getData() const;

        float getLevel() const;

        float getTemperature() const;

        float getFlow() const;

        float getPressure() const;

        // Derived values (for dashboards / decision logic)
        float getFlowUtilization() const;

        float getLevelMargin() const;

        // Config limits (read-only, for decision logic)
        float getMinFlow() const;

        float getMaxFlow() const;

        // Safety checks
        bool isLevelSafe() const;

        bool isTemperatureSafe() const;

        bool isPressureSafe() const;

        bool isTemperatureIdeal() const;

        // IModule
        ModuleType type() const override;

        ModuleDescriptor describe() const override;

        bool setParameter(Param p, double value) override;

        void safeStop() override;
    };
}
