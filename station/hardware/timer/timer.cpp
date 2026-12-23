#include "timer.h"
#include <cstdlib>
#include <string>
#include "jsonTools/readConfig.h"

timer::Timer::Timer() : data(jsonTools::readConfig<hardwareConfig::Timer>(std::string(CONFIG_DIR) + "timer.json")) {
    // One setting for all processes of a run, without editing the file
    const char *speed = std::getenv("H2_SIM_SPEED");
    const double requested = speed ? std::strtod(speed, nullptr) : 0.0;
    if (requested > 0.0) data->speedFactor = requested;
}
