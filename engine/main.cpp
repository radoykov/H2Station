#include <iostream>
// #include "initialSetup/createStation/createStation.h"
#include <zmq_addon.hpp>
#include "fuel.pb.h"
int main(int argc, char *argv[]) {
    // auto station = createStation();
    if (argc < 2) return 1;
    //MQ communication
    //Create context
    zmq::context_t ctx;
    //Create publish socket
    zmq::socket_t sock(ctx, zmq::socket_type::sub);
    sock.set(zmq::sockopt::subscribe, "");
    //Procbuff
    interface::fuelTank::FuelTank itank;

    sock.connect("tcp://127.0.0.1:" + std::string(argv[1]));
    std::cout << "tcp://127.0.0.1:" + std::string(argv[1]) << std::endl;

    zmq::message_t msg;
    sock.recv(msg, zmq::recv_flags::none);
    itank.ParseFromArray(msg.data(), msg.size());
    std::cout << itank.flow() << itank.level() << itank.temperature() << std::endl;
    return 0;
}
