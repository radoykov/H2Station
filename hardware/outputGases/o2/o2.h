#pragma once
#include "../../simulation/update.h"
#include "config/O2Structure.h"

namespace hardware {
    class O2Tank : public simulation::UpdateObj{
    private:
        std::unique_ptr<hardwareConfig::O2Structure> config;
        void update() override;
    public:
        O2Tank();
        explicit O2Tank(std::unique_ptr<hardwareConfig::O2Structure> config);
        ~O2Tank() override;
    };
}
