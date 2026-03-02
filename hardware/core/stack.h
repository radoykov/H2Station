#pragma once
#include <memory>
#include <vector>
#include "./cell.h"
#include "controller.pb.h"
#include "stack.pb.h"
#include "./superClass/superClass.h"
#include "config/stackConfig.h"

namespace hardware {
    class CellStack : public base::SuperClass<hardwareConfig::CellStackStructure, interface::stack::StackData, interface::controller::ClockData> {
    private:
        std::vector<Cell> cells;
        float voltage; //V
        float temperature; // deg.C
        float cellCurrentDensity; // A/cm2
        /**
         * @brief Updates temperature on passed duration
         */
        void updateTemperature(std::chrono::duration<double> sec);
        void calculateVoltage();

        interface::stack::StackData getData() override;

        interface::controller::ClockData giveData();

    public:
        CellStack();

        ~CellStack() override;

        explicit CellStack(std::unique_ptr<hardwareConfig::CellStackStructure> structure);

        //Getters
        float getTemperature() const;

        float getVoltage() const;

        float getCurrent() const;

        //Setters for simulation
        void setTemperature(float temperature);

        void setVoltage(float voltage);

        //Setter for engine
        void setCurrent(float currentDencity);


        void updateObj() override;
    };
}
