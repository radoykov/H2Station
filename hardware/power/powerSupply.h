#pragma once
//power supply for machine

namespace power {
    class PowerSupply {
    private:
        float AC;
        float DC;

    public:
        PowerSupply();

        ~PowerSupply();

        void simulate();

        float getACCurrent() const;

        float getDCCurrent() const;
    };
}
