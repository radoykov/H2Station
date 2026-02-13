#pragma once
#include "./config/CoolerStructure.h"
#include "simulation/update.h"

namespace hardware {
    class Cooler : public simulation::UpdateObj {
    private:
        bool isActive;
        void update() override;
        float temperature;
        std::unique_ptr<hardwareConfig::CoolerStructure> config;
    public:
        Cooler();
        explicit Cooler(std::unique_ptr<hardwareConfig::CoolerStructure> config);

        ~Cooler() override;

        bool getStatus() const;

        void setStatus(bool);
    };
}
