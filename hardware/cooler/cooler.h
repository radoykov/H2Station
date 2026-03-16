#pragma once
#include "./config/CoolerStructure.h"
#include <memory>
#include "controller.pb.h"
#include "telemetry.pb.h"
#include "./superClass/superClass.h"

namespace hardware {
    using configS = hardwareConfig::CoolerStructure;
    using telemetrySendS = interface::telemetry::Cooler;
    using comndQRecvS = interface::commands::Cooler;
    using syncSendS = interface::controller::CoolerDataIn;
    using syncRecvS = interface::controller::CoolerDataOut;

    class Cooler : public base::SuperClass<configS, telemetrySendS, comndQRecvS, syncSendS, syncRecvS> {
    private:
        float temperature;
        float flow;
        //Used vars for calculation
        float stackTemp;
        float pressure;
        //Queues
        //Telemetry
        telemetrySendS sendTelemetryData() override;

        //Engine commands queue
        void recvComnData(const comndQRecvS &data);

        //Synchrolizer
        syncSendS sendSyncData();

        void recvSyncData(const syncRecvS &data);

        void updateObj(int millsec) override;

    public:
        Cooler();

        explicit Cooler(std::unique_ptr<hardwareConfig::CoolerStructure> config);

        ~Cooler() override;

        //Getters
        float getTemperature() const;

        float getFlow() const;
        float getPressure() const;

        //Setters
        void setTemperature(float temperature);

        void setFlow(float flow);
        void setPressure(float pressure);
    };
}
