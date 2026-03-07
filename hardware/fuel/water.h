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
    using syncSendS = interface::controller::WaterTankData;
    using syncRecvS = interface::controller::StackData;

    class Water : public base::SuperClass<configS, telemetrySendS, comndQRecvS, syncSendS, syncRecvS> {
    private:
        float flow;
        float temperature;
        float level;
        //Props that need for calculation
        float cellCurrentDensity;

        /**
        * @brief Calculates the current flow (Liters per second).
        */
        void calculateFlow();

        //Telemetry
        telemetrySendS getData() override;

        //Engine commands queue
        void recvComnQData(const comndQRecvS &data);

        //Inner communication
        syncSendS comnCommitData();

        void retrieveData(const syncRecvS &data);

        //Synchrolizer
        void updateObj() override;

    public:
        Water();

        ~Water() override;

        explicit Water(std::unique_ptr<configS> structure);

        //Getters
        float getLevel() const;

        float getTemperature() const;

        float getFlow() const;

        //Setters only for simulation
        void setFlow(float flow);

        void setLevel(float level);

        void setTemperature(float temperature);
    };
}
