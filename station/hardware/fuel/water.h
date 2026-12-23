#pragma once
#include <memory>
#include "commands.pb.h"
#include "controller.pb.h"
#include "telemetry.pb.h"
#include "config/waterConfig.h"
#include "module/hardwareModule.h"

namespace hardware {
    /**
     * @brief Water supply tank feeding the electrolysis stacks.
     */
    class Water : public base::HardwareModule<hardwareConfig::WaterStructure,
                                              interface::telemetry::FuelTank,
                                              interface::commands::WaterTank,
                                              interface::controller::WaterTankDataIn,
                                              interface::controller::WaterTankDataOut> {
    private:
        float flow = 0.0f; // mL/s
        float temperature = 25.0f; // deg C
        float level = 10.0f; // L
        bool refilling = false; // mains valve open
        float pressure = 0.0f; // bar, relative to the balanced line
        float supplySurplus = 0.0f; // this tank's share of the water surplus, reported by the controller

        interface::telemetry::FuelTank makeTelemetry() const override;

        void applyCommand(const interface::commands::WaterTank &command) override;

        interface::controller::WaterTankDataIn makeSyncOutput() const override;

        void applySyncInput(const interface::controller::WaterTankDataOut &input) override;

    public:
        explicit Water(std::unique_ptr<hardwareConfig::WaterStructure> configParam);

        void update(int elapsedMs) override;

        float getLevel() const;

        float getTemperature() const;

        float getFlow() const;

        float getPressure() const;

        // Setters are used by the simulation terminal only
        void setFlow(float flow);

        void setLevel(float level);

        void setTemperature(float temperature);

        void setPressure(float pressure);
    };
}
