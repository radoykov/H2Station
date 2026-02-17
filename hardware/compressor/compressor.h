#pragma once

namespace hardware {
    class Compressor {
    private:
        float max_outlet_pressure_bar;
        float max_mass_flow_kg_h;
        float compression_efficiency;
        float motor_max_power_kW;
        float current_load_percentage;


    public:
        Compressor();

        ~Compressor();
    };
}
