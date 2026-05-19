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
        double outerPressure; // bar
        double innerPressure; // bar
        float temperature; // deg C
        float valve; //0.0 - 1.0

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
        OxygenTank();

        explicit OxygenTank(std::unique_ptr<hardwareConfig::OxygenStructure> config);

        ~OxygenTank() override;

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
