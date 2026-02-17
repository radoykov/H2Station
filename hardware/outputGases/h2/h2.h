#pragma once
#include "./config/H2Structure.h"
// H2 tank logic
// O2 will be released during production

namespace hardware {
    class H2Tank {
    private:
        int pressure;
        std::unique_ptr<hardwareConfig::H2Structure> config;
    public:
        H2Tank();
        explicit H2Tank(std::unique_ptr<hardwareConfig::H2Structure> config);

        ~H2Tank();

        int getPressure() const;
    };
}
