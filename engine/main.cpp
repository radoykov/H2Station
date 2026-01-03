#include <iostream>
#include "../hardware/electrolyzer/hal/hal.h"
int main() {
    std::cout << "Hydrogen Station Engine Started\n";
    std::cout << get_fuel_temperature() << std::endl;
	int _;
    while (true) {
        std::cin >> _;
		std::cin.ignore();
    	std::cout << get_fuel_temperature() << std::endl;
    }

}