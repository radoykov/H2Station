#pragma once
#include <memory>
#include <vector>
#include "./cell.h"
#include "config/stackConfig.h"

namespace hardware {
    class CellStack {
    private:
        std::vector<Cell> cells;
        float temperature; // deg.C
        float cellCurrentDensity; // A/cm2
        //config
        std::unique_ptr<hardwareConfig::CellStackStructure> config;

        void updateTemperature(float sec);

    public:
        CellStack();

        ~CellStack();

        /**
        * @param structure Configuration
        */
        explicit CellStack(std::unique_ptr<hardwareConfig::CellStackStructure> structure);

        float getTemperature() const;

        float getVoltage();

        float getCurrent() const;

        void setCurrent(float currentDencity);
    };
}
