#include <thread>
#include "./controller.h"
#include "timer/timer.h"
/**
*@brief
 * @param argc
 * @param argv port
 */
int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    controller::Controller controller;
    controller.initConnection(argv[1]);
    auto timer = timer::Timer();

    while (true) {
        controller.sendClock();
        std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(timer.data->sync)));
    }

    return 0;
}
