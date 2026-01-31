#pragma once
#include <memory>
#include "ifuel.h"
#include "config/initial/water.h"

namespace software {
    class Tank {
    private:
        int debit;
        std::unique_ptr<interface::IFuelTank> tank;
        std::unique_ptr<softwareConfig::WaterStruct> props;

    public:
        Tank();

        Tank(std::unique_ptr<softwareConfig::WaterStruct> props, std::unique_ptr<interface::IFuelTank> tank);
    };
}
