#include <iostream>
#include <zmq_addon.hpp>
#include "./stack.h"
#include "./stack.h"
#include "config/read.h"

/**
 * Start point for water tank
 * @param argc 2
 * @param argv File configuragion name
 */
int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\core\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::CellStackStructure>(path.c_str());

    auto stack = hardware::CellStack(std::move(res));
    std::cout << "Working " << stack.getVoltage() << std::endl;

    //MQ
    zmq::context_t ctx(1);
    zmq::socket_t sock(ctx, zmq::socket_type::pull);

    sock.bind("tcp://127.0.0.1:5555");
    std::cout << "Reader waiting on tcp://127.0.0.1:5555\n";

    while (true) {
        zmq::message_t msg;
        sock.recv(msg, zmq::recv_flags::none);
        std::cout << "Received: " << msg.to_string() << std::endl;
    }
}
