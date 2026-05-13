#include <thread>
#include "./controller.h"
#include "config/links.h"
#include "jsonTools/read.h"
#include "timer/timer.h"
#include <iostream>

/**
*@brief
 * @param argc
 * @param argv port
 */
int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\controller\\config\\modules.json";
    auto res = read<hardwareConfig::LinksStructure>(path.c_str());
    auto controller = controller::Controller(std::move(res));
    controller.initConnection(argv[1]);
    auto timer = timer::Timer();
    std::cout << "Controller is ready!" << std::endl;
    while (true) {
        controller.sendClock();
        std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(timer.data->sync)));
    }

    return 0;
}
