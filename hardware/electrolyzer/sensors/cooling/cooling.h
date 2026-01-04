#ifndef COOLING_H
#define COOLING_H
// cooling system for core

#define MAX_COOLANT_TEMPERATURE 100
#define MAX_COOLANT_PRESSURE 700

static int valve = 0;

float read_in_temperature();

float read_out_temperature();

float read_coolant_flow();

int read_pressure();

//gives valve position, when in core is reached working temperature coolant starts to worm up the fuel
int is_valve_open();

void set_valve(int position);

#endif //COOLING_H
