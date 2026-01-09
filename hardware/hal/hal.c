#include "hal.h"
#include "water.h"

//==========FUEL==========//

float get_fuel_current_level() {
    return read_current_level();
}

float get_fuel_temperature() {
    return read_temperature_sensor();
}

float get_fuel_current_flow() {
    return get_current_flow_per_hour();
}

float get_fuel_conductivity() {
    return read_conductivity_sensor();
}
