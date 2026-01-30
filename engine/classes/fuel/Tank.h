#pragma once
#include "ifuel.h"

namespace software {
    class Tank {
        private:
        interface::IFuelTank * tank;

        public:
        Tank();
        ~Tank();
    };
}