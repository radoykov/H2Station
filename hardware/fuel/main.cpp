#include <iostream>
#include <zmq_addon.hpp>
#include "./water.h"
#include "./config/waterConfig.h"
#include "jsonTools/read.h"
#include "fuel.pb.h"
#include "stack.pb.h"
#include <thread>
/**
 * Start point for water tank
 * @param argc 2
 * @param argv File (configuragion name), tcp port e.g. 5000
 */
int main(int argc, char *argv[]) {
    if (argc < 3) return 1;
    std::string path = "C:\\Users\\alexr\\Projects\\H2Station\\hardware\\fuel\\config\\" + std::string(argv[1]);
    auto res = read<hardwareConfig::WaterStructure>(path.c_str());

    auto tank = hardware::Water(std::move(res));
    std::cout << "Working " << tank.getTemperature() << std::endl;

    while (true) {
        tank.startSim(std::chrono::seconds(1));
        //printf 0 due to faster excution of this vs simulation
        std::cout << tank.getFlow() << std::endl;

    }
/*
    //MQ communication
    //Create context
    zmq::context_t ctx(1);
    //Create publish socket
    zmq::socket_t sock(ctx, zmq::socket_type::pub);
    //Procbuff
    interface::fuelTank::FuelTank itank;
    itank.set_flow(5.5);
    itank.set_temperature(tank.getTemperature());
    itank.set_level(20);
    std::string data;
    itank.SerializeToString(&data);

    sock.bind("tcp://127.0.0.1:" + std::string(argv[2]));
    std::cout << "tcp://127.0.0.1:" + std::string(argv[2]) << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    sock.send(zmq::buffer(data), zmq::send_flags::none);

    return 0;*/
}
