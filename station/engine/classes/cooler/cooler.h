#pragma once
#include <memory>
#include "classes/base/base.h"
#include "config/coolerConfig.h"

namespace software {
    class Cooler : public Base<softwareConfig::CoolerStruct, store::ICoolerStore> {
    public:
        Cooler() = default;

        ~Cooler() override = default;

        Cooler(std::unique_ptr<softwareConfig::CoolerStruct> cfg, std::shared_ptr<store::ICoolerStore> st);

        // Commands
        void setFluidFlow(float value);

        // Telemetry snapshot
        softwareConfig::CoolerData getData() const;

        float getTemperature() const;

        float getFlow() const;

        float getThermalHeadroom() const;

        float getThermalLoad() const;

        // Safety check
        bool isTemperatureSafe() const;

        // IModule
        ModuleType type() const override;

        ModuleDescriptor describe() const override;

        bool setParameter(Param p, double value) override;

        void safeStop() override;
    };
}
