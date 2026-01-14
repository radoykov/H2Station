#ifndef POWERSUPPLY_H
#define POWERSUPPLY_H
//power supply for machine

#define MAX_AC_CURRENT 30
#define MAX_AC_VOLTAGE 100
#define MAX_DC_CURRENT 30
#define MAX_DC_VOLTAGE 100
#define WORKING_FREQUENCY 10000 //Hz

float read_current_ac_supply();

float read_voltage_ac_supply();

float read_current_dc_supply();

float reaf_voltage_dc_supply();

#endif //POWERSUPPLY_H
