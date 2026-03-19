#pragma once
#include "telemetry.pb.h"
#include "config/HydrogenStructure.h"
#include "superClass/superClass.h"

namespace hardware {
    using configS = hardwareConfig::HydrogenStructure;
    using telemetrySendS = interface::telemetry::Hydrogen;
    using comndQRecvS = interface::commands::Hydrogen;
    using syncSendS = interface::controller::HydrogenDataIn;
    using syncRecvS = interface::controller::HydrogenDataOut;

    class HydrogenTank : public base::SuperClass<configS, telemetrySendS, comndQRecvS, syncSendS, syncRecvS> {
    private:
        float temperature; // deg C
        int valve; //[0, 100]
        float outerPressure; // bar
        float innerPressure; // bar

        float incomingFlow;
        static constexpr float TEMP_GAIN = 0.01f;
        static constexpr float OUTER_PRESSURE_GAIN = 500.0f;
        static constexpr float INNER_PRESSURE_GAIN = 0.3f;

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
        HydrogenTank();

        explicit HydrogenTank(std::unique_ptr<hardwareConfig::HydrogenStructure> config);

        ~HydrogenTank() override;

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
