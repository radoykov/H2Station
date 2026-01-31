#include "station.h"

software::Station::Station() : machineState(1) {
}

void software::Station::setStackVector(std::vector<std::unique_ptr<Stack> > arr) {
    stacks = std::move(arr);
}

void software::Station::setTankVector(std::vector<std::unique_ptr<Tank> > arr) {
    tanks = std::move(arr);
}