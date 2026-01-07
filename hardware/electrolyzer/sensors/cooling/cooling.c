#include "cooling.h"

float read_in_temperature() { return 70; }
float read_coolant_flow() { return 0.5f; }
float read_out_temperature() { return 50; }
int read_pressure() { return 540; }
int is_valve_open() { return valve; }

void set_valve(const int position) {
    valve = position;
}
