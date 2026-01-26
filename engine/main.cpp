#include <iostream>
#include <memory>
#include "../hal/istack.h"
#include "../hal/ifuel.h"
#include "core/cell.h"
#include "fuel/water.h"
#include "./startup/setup.h"
int main() {/*
    std::cout << "Working..." << std::endl;
    std::unique_ptr<ICellStack> stack = std::make_unique<core::CellStack>();
    std::cout << stack->getVoltage() << std::endl;
    std::cout << stack->getCurrent() << std::endl;
    std::cout << stack->getTemperature() << std::endl;


    std::unique_ptr<IFuelTank> tank = std::make_unique<fuel::Water>();
    std::cout << tank->getFlow() << std::endl;
    std::cout << tank->getTemperature() << std::endl;
    std::cout << tank->getLevel() << std::endl;
*/
    //get .config and pass each .config to OBJECTS

    //Cross from terminal on station and here !!!
    //Inital configuration booster.
    //((name, communication to cloud , stacks, types, ))... specification files passed from cloud
    setup();

    return 0;
}
