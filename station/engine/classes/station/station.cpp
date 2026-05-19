#include "station.h"

software::Station::Station() : machineState(1) {
}

void software::Station::setStacks(std::vector<std::unique_ptr<Stack> > v) { stacks = std::move(v); }
void software::Station::setTanks(std::vector<std::unique_ptr<Water> > v) { tanks = std::move(v); }
void software::Station::setH2Tanks(std::vector<std::unique_ptr<H2> > v) { h2Tanks = std::move(v); }
void software::Station::setO2Tanks(std::vector<std::unique_ptr<O2> > v) { o2Tanks = std::move(v); }
void software::Station::setCoolers(std::vector<std::unique_ptr<Cooler> > v) { coolers = std::move(v); }
