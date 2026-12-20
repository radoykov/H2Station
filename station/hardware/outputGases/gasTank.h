#pragma once
#include <memory>
#include "gasTraits.h"
#include "config/gasTankConfig.h"
#include "module/hardwareModule.h"

namespace hardware {
    /**
     * @brief Output tank collecting the gas produced by the stacks (hydrogen or oxygen).
     *
     * Gas arrives from the controller; the valve position splits it between the
     * tank (inner pressure) and the line in front of the valve (outer pressure).
     * Refueling draws gas out of the tank and cools it.
     *
     * @tparam Traits HydrogenTraits or OxygenTraits
     */
    template<typename Traits>
    class GasTank : public base::HardwareModule<hardwareConfig::GasTankStructure,
                                                typename Traits::TelemetryMsg,
                                                typename Traits::CommandMsg,
                                                typename Traits::SyncOutMsg,
                                                typename Traits::SyncInMsg> {
    private:
        using Base = base::HardwareModule<hardwareConfig::GasTankStructure, typename Traits::TelemetryMsg,
                                          typename Traits::CommandMsg, typename Traits::SyncOutMsg,
                                          typename Traits::SyncInMsg>;
        using TelemetryMsg = typename Traits::TelemetryMsg;
        using CommandMsg = typename Traits::CommandMsg;
        using SyncOutMsg = typename Traits::SyncOutMsg;
        using SyncInMsg = typename Traits::SyncInMsg;

        float temperature; // deg C
        float valve = 0.0f; // 0.0 closed - 1.0 open
        double outerPressure = 0.0; // bar
        double innerPressure = 0.0; // bar
        float incomingFlow = 0.0f; // from the controller
        float refuelingFlow = 0.0f; // ISO 13984

        void accumulateGas(float seconds);

        void drawRefuelingGas(float seconds);

        TelemetryMsg makeTelemetry() const override;

        void applyCommand(const CommandMsg &command) override;

        SyncOutMsg makeSyncOutput() const override;

        void applySyncInput(const SyncInMsg &input) override;

    public:
        explicit GasTank(std::unique_ptr<hardwareConfig::GasTankStructure> configParam);

        void update(int elapsedMs) override;

        double getOuterPressure() const;

        double getInnerPressure() const;

        float getTemperature() const;

        float getValve() const;

        float getIncomingFlow() const;

        float getRefuelingFlow() const;

        bool isRefueling() const;

        // Setters are used by the simulation terminal and tests
        void setOuterPressure(double value);

        void setInnerPressure(double value);

        void setTemperature(float value);

        void setValve(float position);

        void setIncomingFlow(float value);

        // A positive flow starts refueling, anything else stops it
        void setRefuelingFlow(float value);
    };

    using HydrogenTank = GasTank<HydrogenTraits>;
    using OxygenTank = GasTank<OxygenTraits>;

    extern template class GasTank<HydrogenTraits>;
    extern template class GasTank<OxygenTraits>;
}
