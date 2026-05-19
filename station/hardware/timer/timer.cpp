#include "timer.h"
#include "jsonTools/read.h"

timer::Timer::Timer() {
    //Reading Timer data
    std::string timersPath = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\timer\\timer.json";
    this->data = read<hardwareConfig::Timer>(timersPath.c_str());
}

timer::Timer::~Timer() {
}

