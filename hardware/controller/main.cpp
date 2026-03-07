#include <iostream>
#include <thread>
#include "./controller.h"

/**
*@brief
 * @param argc
 * @param argv port
 */
int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    controller::Controller controller;
    controller.initConnection(argv[1]);

    while (true) {
        controller.sendClock();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    return 0;
}
