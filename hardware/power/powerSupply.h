#pragma once
//power supply for machine
namespace hardware {
    class PowerSupply {
    private:
        float AC;
        float DC;

    public:
        PowerSupply();

        ~PowerSupply();

        float getACCurrent() const;

        float getDCCurrent() const;
    };
}
