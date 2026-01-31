#pragma once
#include <memory>
#include <vector>
#include "classes/stack/stack.h"
#include "classes/water/Tank.h"

namespace software {
    class Station {
    private:
        int machineState;//idel working .......
        std::vector<std::unique_ptr<Stack> > stacks;
        std::vector<std::unique_ptr<Tank> > tanks;

    public:
        Station();
        void setStackVector(std::vector<std::unique_ptr<Stack> > arr);
        void setTankVector(std::vector<std::unique_ptr<Tank> > arr);
    };
}