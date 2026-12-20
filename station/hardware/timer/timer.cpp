#include "timer.h"
#include <string>
#include "jsonTools/readConfig.h"

timer::Timer::Timer() : data(jsonTools::readConfig<hardwareConfig::Timer>(std::string(CONFIG_DIR) + "timer.json")) {
}
