#include <iostream>
// #include "initialSetup/createStation/createStation.h"
#include <zmq_addon.hpp>
#include "fuel.pb.h"

int main(int argc, char *argv[]) {
    // auto station = createStation();
    // if (argc < 2) return 1;
    //MQ communication
    zmq::context_t ctx;
    zmq::socket_t sock(ctx, zmq::socket_type::sub);

    sock.connect("tcp://127.0.0.1:5000");
    sock.set(zmq::sockopt::subscribe, "");
    while (1) {
        zmq::message_t msg;
        auto result = sock.recv(msg, zmq::recv_flags::dontwait);
        if (result) {
            interface::fuelTank::FuelTank ft;
            ft.ParseFromArray(msg.data(), msg.size());
            std::cout << "Received: " << ft.flow() << " " << ft.level() << " " << ft.temperature() << std::endl;
        }
    }
    return 0;
}
