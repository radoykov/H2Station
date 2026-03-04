#pragma once

#include <thread>
#include <zmq_addon.hpp>

namespace messages {
    // template<typename T>
    class Metrics {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;

    public:
        Metrics() : ctx(1), socket(ctx, zmq::socket_type::pub) {
        }

        ~Metrics() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }


        void recv() {

        }


        void startReceivingMetrics(const std::string &port) {
            this->socket.bind("tcp://127.0.0.1:" + port);
            //Wait to bind on some port
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        void stopReceivingMetrics() {
            this->socket.close();
        }
    };
}
