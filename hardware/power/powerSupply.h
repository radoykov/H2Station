#pragma once
#include "simulation/update.h"

//power supply for machine
namespace hardware {
    class PowerSupply : public simulation::UpdateObj {
    private:
        float max_total_power_kW;
        float conversion_efficiency; //Station need DC
        float dc_voltage_max;
        float dc_current_max;
        float current_power_output_kW;

    public:
        PowerSupply();

        ~PowerSupply() override;

    };
}
