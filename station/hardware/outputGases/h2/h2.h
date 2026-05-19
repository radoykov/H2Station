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
        float valve; // 0.0 - 1.0
        double outerPressure; // 200 – 700 bar
        double innerPressure; // 350 – 700 bar

        float incomingFlow;
        //ISO 13984
        bool isRefueling;
        float refuelingFlow;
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
        double getOuterPressure() const;

        double getInnerPressure() const;

        float getTemperature() const;

        float getValve() const;

        float getRefuelingFlow() const;

        //Setters
        void setOuterPressure(double outerPressure);

        void setInnerPressure(double innerPressure);

        void setTemperature(float temperature);

        void setValve(float val);

        void setRefuelingFlow(float refuelingFlow);

        //Fueling
        void refueling(float sec);
    };
}
