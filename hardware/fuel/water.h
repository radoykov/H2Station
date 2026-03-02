#pragma once
#include <memory>
#include "controller.pb.h"
#include "fuel.pb.h"
#include "./superClass/superClass.h"
#include "config/waterConfig.h"

namespace hardware {
    class Water : public base::SuperClass<hardwareConfig::WaterStructure, interface::fuelTank::FuelTank, interface::controller::ClockData, interface::controller::ClockData> {
    private:
        float flow;
        float temperature;
        float level;
        //Props that need for calculation

        /**
        * @brief Calculates the current flow (Liters per second).
        */
        void calculateFlow();


        interface::fuelTank::FuelTank getData() override;

        interface::controller::ClockData commCommitData();

        void retrieveData(const interface::controller::ClockData &data);

    public:
        float cellCurrentDensity;
        Water();

        ~Water() override;

        explicit Water(std::unique_ptr<hardwareConfig::WaterStructure> structure);

        //Getters
        float getLevel() const;

        float getTemperature() const;

        float getFlow() const;

        //Setters only for simulation
        void setFlow(float flow);

        void setLevel(float level);

        void setTemperature(float temperature);


        void updateObj() override;

    };
}
