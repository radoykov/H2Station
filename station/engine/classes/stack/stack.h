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

        // Safety checks
        bool isTemperatureSafe() const;

        bool isTemperatureIdeal() const;

        bool isCurrentDensitySafe() const;

        bool isVoltageSafe() const;
    };
}
