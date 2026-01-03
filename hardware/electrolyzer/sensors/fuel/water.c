#include "water.h"

float read_current_level() {
    return 15;
}

//simple linear increasing in temperature
float read_temperature_sensor() {
	static int t = 50;
	t++;
    return t;
}
float get_current_flow_per_hour() {
    return 2.2;
}
float read_conductivity_sensor() {
    return 3;
}