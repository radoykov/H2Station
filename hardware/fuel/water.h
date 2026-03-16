#pragma once
#include <memory>
#include "controller.pb.h"
#include "telemetry.pb.h"
#include "commands.pb.h"
#include "./superClass/superClass.h"
#include "config/waterConfig.h"

namespace hardware {
    //Structures in use
    using configS = hardwareConfig::WaterStructure;
    using telemetrySendS = interface::telemetry::FuelTank;
    using comndQRecvS = interface::commands::WaterTank;
    using syncSendS = interface::controller::WaterTankDataIn;
    using syncRecvS = interface::controller::WaterTankDataOut;

    class Water : public base::SuperClass<configS, telemetrySendS, comndQRecvS, syncSendS, syncRecvS> {
    private:
        float flow;
        float temperature;
        float level;
        //Props that need for calculation
        float cellCurrentDensity;
        float pressure;
        static constexpr float FLOW_TO_PRESSURE = 100000.0f; // bar/(L/s)

        //Telemetry
        telemetrySendS sendTelemetryData() override;

        //Engine commands queue
        void recvComnData(const comndQRecvS &data);

        //Synchrolizer
        syncSendS sendSyncData();

        void recvSyncData(const syncRecvS &data);

        void updateObj(int millsecUpdate) override;

    public:
        Water();

        ~Water() override;

        explicit Water(std::unique_ptr<configS> structure);

        //Getters
        float getLevel() const;

        float getTemperature() const;

        float getFlow() const;

        float getPressure() const;

        //Setters only for simulation
        void setFlow(float flow);

        void setLevel(float level);

        void setTemperature(float temperature);

        void setPressure(float pressure);
    };
}
