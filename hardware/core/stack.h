#pragma once
#include <memory>
#include <vector>
#include "./cell.h"
#include "istack.h"
#include "./config/stack/structure.h"

namespace hardware {
    class CellStack : public interface::ICellStack {
    private:
        std::vector<Cell> cells;
        float temperature; // deg.C
        float cellCurrentDensity; // A/cm2
        //config
        std::unique_ptr<hardwareConfig::CellStackStructure> config;
    public:
        CellStack();

        /**
        * @param structure Configuration needed
        */
        explicit CellStack(std::unique_ptr<hardwareConfig::CellStackStructure> structure);

        float getTemperature() const override;

        float getVoltage() const override;

        float getCurrent() const override;

        void setCurrent(float currentDencity) override;

        void updateTemperature(float sec) override;
    };
}
