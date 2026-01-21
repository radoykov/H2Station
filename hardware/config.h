#pragma once

#include "fuel/utils.h"
//Water, Degrees Celsius
constexpr float min_temperature = 5.0f;
constexpr float ideal_temperature_min = 15.0f;
constexpr float ideal_temperature_max = 25.0f;
constexpr float max_temperature = 40.0f;
//Liters
constexpr float min_level = 2.0f;

//Power, A
constexpr int max_ac_current = 30; //system
constexpr int max_ac_voltage = 220; //system
constexpr int max_dc_current = 15; //battery
constexpr int max_dc_voltage = 200; //battery

//H2, bars
constexpr int max_pressure = 350;
constexpr float max_leaking_pressure = 0.001f;

//PEM cells are using only DC
constexpr float max_operating_temperature = 80; //degrees
constexpr float min_operating_temperature = 50;
constexpr float min_current = 2; //A
constexpr float max_current = 3;
constexpr float min_voltage = 1.23;//V
constexpr float max_voltage = 1.5;