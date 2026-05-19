#include "timer.h"
#include "jsonTools/read.h"

timer::Timer::Timer() {
    //Reading Timer data
    std::string timersPath = std::string(CONFIG_DIR) + "timer.json";
    this->data = read<hardwareConfig::Timer>(timersPath.c_str());
}

timer::Timer::~Timer() {
}

