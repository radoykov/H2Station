#pragma once
#include "telemetry.pb.h"
#include "config/OxygenStructure.h"
#include "superClass/superClass.h"

namespace hardware {
    using configS = hardwareConfig::OxygenStructure;
    using telemetrySendS = interface::telemetry::Oxygen;
    using comndQRecvS = interface::commands::Oxygen;
    using syncSendS = interface::controller::OxygenDataIn;
    using syncRecvS = interface::controller::OxygenDataOut;

    class OxygenTank : public base::SuperClass<configS, telemetrySendS, comndQRecvS, syncSendS, syncRecvS> {
    private:
        float outerPressure; // bar
        float innerPressure; // bar
        float temperature; // deg C
        int valve; //[0, 100]

        float incomingFlow;
        static constexpr float TEMP_GAIN = 0.01f;
        static constexpr float OUTER_PRESSURE_GAIN = 0.05f;
        static constexpr float INNER_PRESSURE_GAIN = 0.1f;

        //Telemetry
        telemetrySendS sendTelemetryData() override;

        //Engine commands queue
        void recvComnData(const comndQRecvS &data);

        //Synchrolizer
        syncSendS sendSyncData();

        void recvSyncData(const syncRecvS &data);

        void updateInnerValues(float sec);

        void updateObj(int millsec) override;

    public:
        OxygenTank();

        explicit OxygenTank(std::unique_ptr<hardwareConfig::OxygenStructure> config);

        ~OxygenTank() override;

        //Getters
        float getOuterPressure() const;

        float getInnerPressure() const;

        float getTemperature() const;

        int getValve() const;

        //Setters
        void setOuterPressure(float outerPressure);

        void setInnerPressure(float innerPressure);

        void setTemperature(float temperature);

        void setValve(int val);
    };
}
