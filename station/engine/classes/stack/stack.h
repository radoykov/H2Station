#pragma once
#include <memory>
#include "classes/base/base.h"
#include "config/stackConfig.h"

namespace software {
    class Stack : public Base<softwareConfig::StackStruct, store::IStackStore> {
    public:
        Stack() = default;

        ~Stack() override = default;

        Stack(std::unique_ptr<softwareConfig::StackStruct> cfg, std::shared_ptr<store::IStackStore> st);

        // Commands
        bool setCurrentDensity(float value);

        // Telemetry snapshot
        softwareConfig::StackData getData() const;

        float getTemperature() const;

        float getCurrentDensity() const;

        float getCurrent() const;

        float getVoltage() const;

        // Derived values (for dashboards / decision logic)
        float getPowerKw() const;

        float getHydrogenRateKgPerHour() const;

        float getEfficiency() const;

        float getLoadFactor() const;

        // Config limits (read-only, for decision logic)
        float getMinCurrentDensity() const;

        float getMaxCurrentDensity() const;

        float getMaxOperatingTemperature() const;

        // Safety checks
        bool isTemperatureSafe() const;

        bool isTemperatureIdeal() const;

        bool isCurrentDensitySafe() const;

        bool isVoltageSafe() const;

        // IModule
        ModuleType type() const override;

        ModuleDescriptor describe() const override;

        bool setParameter(Param p, double value) override;

        void safeStop() override;
    };
}
