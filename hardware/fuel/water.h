#pragma once
#include <memory>
#include "fuel.pb.h"
#include "config/waterConfig.h"
#include "superClass/superClass.h"

namespace hardware {
    class Water : public base::SuperClass<hardwareConfig::WaterStructure, interface::fuelTank::FuelTank> {
    private:
        float flow;
        float temperature;
        float level;

        /**
        * @brief Calculates the current flow (Liters per second).
        */
        void calculateFlow(float cellCurrentDensity);


        interface::fuelTank::FuelTank getData() override;
    public:
        Water();

        ~Water() override;

        explicit Water(const std::string &id, std::unique_ptr<hardwareConfig::WaterStructure> structure);

        //Getters
        float getLevel() const;

        float getTemperature() const;

        float getFlow() const;

        //Setters
        void setFlow(float flow);

        void setLevel(float level);

        void setTemperature(float temperature);
        //other

        void updateObj() override;

    };
}
