#pragma once
#include <string>
#include <thread>
#include <memory>
#include <zmq_addon.hpp>
#include "ports/iMetrics.h"

namespace adapters {
    template<typename T>
    class Metrics : public ports::IMetrics<T>{
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;

    public:
        Metrics()
            : ctx(1), socket(ctx, zmq::socket_type::sub) {
        }

        ~Metrics() override { stop(); }

        void initCommunication(const std::string &port) {
            socket.bind("tcp://127.0.0.1:" + port);
            //Wait for connection
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        void stop() {
            socket.close();
        }

        T get() {
            T data{};

            // Receive and discard the topic frame first
            zmq::message_t topic;
            if (!socket.recv(topic, zmq::recv_flags::dontwait))
                return data;

            // Receive the actual payload
            zmq::message_t payload;
            if (!socket.recv(payload, zmq::recv_flags::dontwait))
                return data;

            data.ParseFromArray(payload.data(), payload.size());
            return data;
        }
    };
}
