#include "compressor.h"

hardware::Compressor::Compressor() : max_outlet_pressure_bar(0), max_mass_flow_kg_h(0), compression_efficiency(0),
                                     motor_max_power_kW(0), current_load_percentage(0) {
}
hardware::Compressor::~Compressor() {

}

void hardware::Compressor::update() {

}
