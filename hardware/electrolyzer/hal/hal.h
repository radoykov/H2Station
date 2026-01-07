#ifndef HAL_H
#define HAL_H
//hardware abstraction layer
#ifdef __cplusplus
extern "C" {

#endif

//==========FUEL==========//

float get_fuel_current_level();

float get_fuel_temperature();

float get_fuel_current_flow();

float get_fuel_conductivity();

#ifdef __cplusplus
}
#endif

#endif /* HAL_H */
