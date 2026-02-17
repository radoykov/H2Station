#pragma once
#include "./config/CoolerStructure.h"

namespace hardware {
    class Cooler {
    private:
        bool isActive;
        float temperature;
        std::unique_ptr<hardwareConfig::CoolerStructure> config;
    public:
        Cooler();
        explicit Cooler(std::unique_ptr<hardwareConfig::CoolerStructure> config);

        ~Cooler();

        bool getStatus() const;

        void setStatus(bool);
    };
}
