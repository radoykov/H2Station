#ifndef H2_H
#define H2_H
// H2 tank logic
// O2 will be released during production
#define MAX_PRESSURE 350 //trucks
#define MAX_LEAKING_PRESSURE 0.001 //for leaking

int read_pressure();

float read_purity_sensor();

float read_current_flow();

#endif //H2_H
