#pragma once

#include <thread>
#include <zmq_addon.hpp>
#include "commands.pb.h"

namespace messages {
    class Actions {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;

    public:
        Actions() : ctx(1), socket(ctx, zmq::socket_type::router) {
        }

        ~Actions() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        void initCommunication(const std::string &port) {
            socket.connect("tcp://127.0.0.1:" + port);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        template<typename T>
        void sendOrder() {
        }

        template<typename T>
        void msgCheck() {
            zmq::message_t payload;
            if (!socket.recv(payload, zmq::recv_flags::dontwait))
                return;
            // T data;
            // if (!data.ParseFromArray(payload.data(), payload.size()))return;
        }


        void destroyCommunication() {
            socket.close();
        }
    };
}
