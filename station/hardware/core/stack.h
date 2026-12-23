#pragma once
#include <memory>
#include <vector>
#include "cell.h"
#include "commands.pb.h"
#include "controller.pb.h"
#include "telemetry.pb.h"
#include "config/stackConfig.h"
#include "module/hardwareModule.h"

namespace hardware {
    /**
     * @brief Electrolysis stack: a series of cells sharing current and temperature.
     */
    class CellStack : public base::HardwareModule<hardwareConfig::CellStackStructure,
                                                  interface::telemetry::StackData,
                                                  interface::commands::Stack,
                                                  interface::controller::StackDataIn,
                                                  interface::controller::StackDataOut> {
    private:
        std::vector<Cell> cells;
        float voltage = 0.0f; // V
        float temperature; // deg C
        float cellCurrentDensity = 0.0f; // A/cm2
        float coolantTemperature; // deg C, reported by the controller
        float coolantFlow = 0.0f; // L/min, reported by the controller

        void updateTemperature(double seconds);

        void calculateVoltage();

        interface::telemetry::StackData makeTelemetry() const override;

        void applyCommand(const interface::commands::Stack &command) override;

        interface::controller::StackDataIn makeSyncOutput() const override;

        void applySyncInput(const interface::controller::StackDataOut &input) override;

    public:
        explicit CellStack(std::unique_ptr<hardwareConfig::CellStackStructure> configParam);

        void update(int elapsedMs) override;

        float getTemperature() const;

        float getVoltage() const;

        float getCurrentDensity() const;

        // Summed over all cells (cm2); reported to the controller during the handshake
        float getElectrodeArea() const;

        // Setters are used by the simulation terminal only
        void setTemperature(float temperature);

        void setVoltage(float voltage);

        void setCurrentDensity(float currentDensity);
    };
}
