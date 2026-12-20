#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>
#include "controller.h"
#include "config/linksConfig.h"
#include "jsonTools/readConfig.h"
#include "timer/timer.h"

namespace {
    volatile std::sig_atomic_t running = 1;

    void onSignal(int) { running = 0; }
}

/**
 * Controller process: the simulated physical plant connecting all hardware modules.
 * Usage: controller <sync port>
 */
int main(int argc, char *argv[]) {
    std::signal(SIGTERM, onSignal);
    std::signal(SIGINT, onSignal);

    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <sync port>" << std::endl;
        return 1;
    }

    controller::Controller controller(
        jsonTools::readConfig<hardwareConfig::LinksStructure>(std::string(CONFIG_DIR) + "modules.json"));
    controller.initConnection(argv[1]);

    const timer::Timer timer;
    const auto tickInterval = std::chrono::milliseconds(static_cast<int>(timer.data->sync));
    std::cout << "Controller is ready!" << std::endl;
    while (running) {
        controller.sendClock();
        std::this_thread::sleep_for(tickInterval);
    }

    controller.destroyConnection();
    return 0;
}
