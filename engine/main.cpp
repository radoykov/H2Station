#include <iostream>
// #include "initialSetup/createStation/createStation.h"
#include <thread>
#include <zmq_addon.hpp>

#include "commands.pb.h"
#include "fuel.pb.h"

int main(int argc, char *argv[]) {
    // auto station = createStation();
    // if (argc < 2) return 1;
    //MQ communication
    // zmq::context_t ctx;
    // zmq::socket_t sock(ctx, zmq::socket_type::sub);
    //
    // sock.bind("tcp://127.0.0.1:5000");
    // sock.set(zmq::sockopt::subscribe, "");
    // while (true) {
    //     zmq::message_t msg;
    //     auto result = sock.recv(msg, zmq::recv_flags::dontwait);
    //     if (result) {
    //         interface::fuelTank::FuelTank ft;
    //         ft.ParseFromArray(msg.data(), msg.size());
    //         std::cout << "Received: " << ft.flow() << " " << ft.level() << " " << ft.temperature() << std::endl;
    //         result = 0;
    //     }
    // }
    // enum class ModuleState {
    //     OFF,
    //     STARTING,
    //     RUNNING,
    //     STOPPING,
    //     ERROR
    // };
    zmq::context_t ctx;
    zmq::socket_t sock(ctx, zmq::socket_type::router);

    sock.bind("tcp://127.0.0.1:5001");
    // this_thread::sleep_for(std::chrono::milliseconds(100));
    interface::commands::WaterTank w;
    w.set_command(interface::commands::WaterTank::SetWaterFlow);
    w.set_value(123);
    sock.send(zmq::buffer(w.SerializeAsString()), zmq::send_flags::none);
    // /*
    while (true) {
    //     zmq::message_t msg;
    //     if (!sock.recv(msg, zmq::recv_flags::dontwait))continue;
    //         interface::commands::HardwareMsg emsg;
    //         emsg.ParseFromArray(msg.data(), msg.size());
    //         std::cout << "Received: " << emsg.errormsg() << std::endl;
    //     return 0;
    }
}
