#pragma once
#include <memory>
#include "classes/base/base.h"
#include "config/hydConfig.h"

namespace software {
    class H2 : public Base<softwareConfig::H2Struct, store::IHydrogenStore> {
    public:
        H2() = default;

        ~H2() override = default;

        H2(std::unique_ptr<softwareConfig::H2Struct> cfg, std::shared_ptr<store::IHydrogenStore> st);

        // Commands
        bool startRefueling();

        bool stopRefueling();

        bool setValve(float pos);

        // Telemetry snapshot
        softwareConfig::HydrogenData getData() const;

        double getOuterPressure() const;

        double getInnerPressure() const;

        float getTemperature() const;

        float getValvePos() const;

        float getFillFraction() const;

        double getPressureMarginBar() const;

        // Safety checks
        bool isOuterPressureSafe() const;

        bool isInnerPressureSafe() const;

        bool isTemperatureSafe() const;

        // IModule
        ModuleType type() const override;

        ModuleDescriptor describe() const override;

        bool setParameter(Param p, double value) override;

        void safeStop() override;
    };
}
