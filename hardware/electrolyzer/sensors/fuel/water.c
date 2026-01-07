#include "water.h"

float read_current_level() {
    return 15;
}

//simple linear increasing in temperature
float read_temperature_sensor() {
    static float t = 50;
    t += 0.1f;
    return t;
}

float get_current_flow_per_hour() { return 2.2f; }

float read_conductivity_sensor() {
    return 3;
}
