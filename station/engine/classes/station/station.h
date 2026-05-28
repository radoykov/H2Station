#pragma once
#include <memory>
#include <vector>
#include "classes/stack/stack.h"
#include "classes/water/water.h"
#include "classes/h2/h2.h"
#include "classes/o2/o2.h"
#include "classes/cooler/cooler.h"

namespace software {
    enum MachineStates {
        RUNNING,
        INACTIVE,
        MAINTENANCE,
        ERROR
    };
    class Station {
    private:
        MachineStates machineState;
        std::vector<std::unique_ptr<Stack> > stacks;
        std::vector<std::unique_ptr<Water> > tanks;
        std::vector<std::unique_ptr<H2> > h2Tanks;
        std::vector<std::unique_ptr<O2> > o2Tanks;
        std::vector<std::unique_ptr<Cooler> > coolers;

    public:
        Station();

        void setStacks(std::vector<std::unique_ptr<Stack> > v);

        void setTanks(std::vector<std::unique_ptr<Water> > v);

        void setH2Tanks(std::vector<std::unique_ptr<H2> > v);

        void setO2Tanks(std::vector<std::unique_ptr<O2> > v);

        void setCoolers(std::vector<std::unique_ptr<Cooler> > v);

        // Accessors for engine logic
        std::vector<std::unique_ptr<Stack> > &getStacks();
        std::vector<std::unique_ptr<Water> > &getWaterTanks();
        std::vector<std::unique_ptr<H2> > &getH2Tanks();
        std::vector<std::unique_ptr<O2> > &getO2Tanks();
        std::vector<std::unique_ptr<Cooler> > &getCoolers();
    };
} // namespace software
