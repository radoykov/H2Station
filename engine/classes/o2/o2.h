#pragma once
#include <memory>
#include "classes/base/base.h"
#include "config/oxyConfig.h"

namespace software {
    class O2 : public Base<softwareConfig::O2Struct, store::IOxygenStore> {
    public:
        O2() = default;

        ~O2() override = default;

        O2(std::unique_ptr<softwareConfig::O2Struct> cfg, std::shared_ptr<store::IOxygenStore> st);

        // Commands
        bool startRefueling();

        bool stopRefueling();

        bool setValve(float pos);

        // Telemetry snapshot
        softwareConfig::OxygenData getData() const;

        double getOuterPressure() const;

        double getInnerPressure() const;

        float getTemperature() const;

        float getValvePos() const;

        // Safety checks
        bool isOuterPressureSafe() const;

        bool isInnerPressureSafe() const;

        bool isTemperatureSafe() const;
    };
}
