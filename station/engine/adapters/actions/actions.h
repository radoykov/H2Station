#pragma once
#include <thread>
#include <string>
#include <atomic>
#include <mutex>
#include <zmq_addon.hpp>
#include "ports/iHardwareActions.h"

namespace adapters {
    class Actions : public ports::IHardwareActions {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        float connectionOrBindTime;
        // ZMQ sockets are not thread-safe, and the engine and safety threads both send.
        std::mutex sockMtx;
        // Set when the last command went unacknowledged; read from other threads.
        std::atomic<bool> errorACK;

    public:
        Actions();

        ~Actions() override;

        void initCommunication(const std::string &port);

        void sendData(const std::string &mqId, interface::commands::CommandEnvelope cmd) override;

        bool getErrorACKFlag() const override;
    };
}
