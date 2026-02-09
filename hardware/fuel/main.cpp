#include <iostream>
#include <zmq_addon.hpp>
#include "./water.h"
#include "./waterConfig.h"
#include "config/read.h"

/**
 * Start point for water tank
 * @param argc 2
 * @param argv File configuragion name
 */
int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\fuel\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::WaterStructure>(path.c_str());

    auto tank = hardware::Water(std::move(res));
    std::cout << "Working " << tank.getTemperature() << std::endl;

    //MQ

    zmq::context_t ctx(1);
    zmq::socket_t sock(ctx, zmq::socket_type::push);

    sock.connect("tcp://127.0.0.1:5555");
    std::cout << "Writer connected to tcp://127.0.0.1:5555\n";

    while (true) {
        std::string text;
        std::getline(std::cin, text);
        sock.send(zmq::buffer(text), zmq::send_flags::none);
    }

    return 0;
}
