#pragma once
#include <memory>
#include "commands.pb.h"
#include "controller.pb.h"
#include "telemetry.pb.h"
#include "config/coolerConfig.h"
#include "module/hardwareModule.h"

namespace hardware {
    /**
     * @brief Coolant loop that removes heat from the stacks.
     */
    class Cooler : public base::HardwareModule<hardwareConfig::CoolerStructure,
                                               interface::telemetry::Cooler,
                                               interface::commands::Cooler,
                                               interface::controller::CoolerDataIn,
                                               interface::controller::CoolerDataOut> {
    private:
        float temperature; // deg C
        float flow = 0.0f; // L/min
        float stackTemperature; // deg C, average reported by the controller

        interface::telemetry::Cooler makeTelemetry() const override;

        void applyCommand(const interface::commands::Cooler &command) override;

        interface::controller::CoolerDataIn makeSyncOutput() const override;

        void applySyncInput(const interface::controller::CoolerDataOut &input) override;

    public:
        explicit Cooler(std::unique_ptr<hardwareConfig::CoolerStructure> configParam);

        void update(int elapsedMs) override;

        float getTemperature() const;

        float getFlow() const;

        void setTemperature(float temperature);

        void setFlow(float flow);
    };
}
