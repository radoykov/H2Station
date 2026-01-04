#ifndef CELL_H
#define CELL_H
//electrolysis PEM cell

#define MAX_OPERATING_TEMPERATURE 80 //degrees
#define MIN_OPERATING_TEMPERATURE 50
#define MIN_CURRENT 2 // A/cm2
#define MAX_CURRENT 3 // A/cm2
#define MIN_VOLTAGE 1.23
#define MAX_VOLTAGE 1.5
#define MAX_DIFFERENTIAL_PRESSURE 40 //bar
#define MIN_DIFFERENTIAL_PRESSURE 20
#define CAPACITY 36 //cm2

float read_temperature();

float read_voltage();

float read_diff_pressure();


#endif //CELL_H
