#include "station.h"

software::Station::Station() : machineState(1) {
}

void software::Station::setStacks(std::vector<std::unique_ptr<Stack> > v) { stacks = std::move(v); }
void software::Station::setTanks(std::vector<std::unique_ptr<Water> > v) { tanks = std::move(v); }
void software::Station::setH2Tanks(std::vector<std::unique_ptr<H2> > v) { h2Tanks = std::move(v); }
void software::Station::setO2Tanks(std::vector<std::unique_ptr<O2> > v) { o2Tanks = std::move(v); }
void software::Station::setCoolers(std::vector<std::unique_ptr<Cooler> > v) { coolers = std::move(v); }

std::vector<std::unique_ptr<software::Stack> > &software::Station::getStacks() { return stacks; }
std::vector<std::unique_ptr<software::Water> > &software::Station::getWaterTanks() { return tanks; }
std::vector<std::unique_ptr<software::H2> > &software::Station::getH2Tanks() { return h2Tanks; }
std::vector<std::unique_ptr<software::O2> > &software::Station::getO2Tanks() { return o2Tanks; }
std::vector<std::unique_ptr<software::Cooler> > &software::Station::getCoolers() { return coolers; }
