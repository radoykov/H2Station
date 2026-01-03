#ifndef WATER_H
#define WATER_H
#ifdef __cplusplus
extern "C" {
#endif

//water tank functionality

#define MIN_LEVEL 2
#define MAX_LEVEL 30
#define MIN_TEMPERATURE 1
#define MAX_TEMPERATURE 99
#define MAX_CONDUCTIVITY 800
#define OPTIMAL_CONDUCTIVITY 5

float read_current_level();
float read_temperature_sensor();
//liters per hour
float get_current_flow_per_hour();
//microsiemens per centimeter
float read_conductivity_sensor();

#ifdef __cplusplus
}
#endif
#endif /*WATER_H*/