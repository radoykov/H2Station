#pragma once
#include <memory>
#include <vector>
#include "./cell.h"
#include "controller.pb.h"
#include "telemetry.pb.h"
#include "./superClass/superClass.h"
#include "config/stackConfig.h"

namespace hardware {
    using configS = hardwareConfig::CellStackStructure;
    using telemetrySendS = interface::telemetry::StackData;
    using comndQRecvS = interface::commands::Stack;
    using syncSendS = interface::controller::StackDataIn;
    using syncRecvS = interface::controller::StackDataOut;

    class CellStack : public base::SuperClass<configS, telemetrySendS, comndQRecvS, syncSendS, syncRecvS> {
    private:
        std::vector<Cell> cells;
        float voltage; //V
        float temperature; // deg.C
        float cellCurrentDensity; // A/cm2
        //Others
        float coolantTemperature;

        /**
         * @brief Updates temperature on passed duration
         */
        void updateTemperature(double sec);

        void calculateVoltage();

        //Telemetry
        telemetrySendS sendTelemetryData() override;

        //Engine commands queue
        void recvComnData(const comndQRecvS &data);

        //Synchrolizer
        syncSendS sendSyncData();

        void recvSyncData(const syncRecvS &data);

        void updateObj(int millsec) override;

    public:
        CellStack();

        ~CellStack() override;

        explicit CellStack(std::unique_ptr<configS> structure);

        //Getters
        float getTemperature() const;

        float getVoltage() const;

        float getCurrentDensity() const;

        //In main used
        int getActiveArea() const;

        //Setters for simulation
        void setTemperature(float temperature);

        void setVoltage(float voltage);

        void setCurrentDensity(float currentDensity);
    };
}
