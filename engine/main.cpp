#include <iostream>
#include "../hardware/electrolyzer/hal/hal.h"
int main() {
    std::cout << "Hydrogen Station Engine Started\n";
    std::cout << read_temperature_sensor() << std::endl;

    //while (true) {
        // read sensors
        // control system
        // safety checks
    //}

}