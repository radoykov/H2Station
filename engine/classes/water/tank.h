#pragma once
#include <memory>
#include "../../config/water.h"
#include "classes/base/base.h"

namespace software {
    class Tank : Base<softwareConfig::WaterStruct> {
    private:
        int debit;
    public:
        Tank();

        explicit Tank(std::unique_ptr<softwareConfig::WaterStruct> s);
    };
}
