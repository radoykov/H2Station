#pragma once

#include <thread>
#include <zmq_addon.hpp>
#include "commands.pb.h"

namespace messageQueues {
    template<typename T>
    class Commands {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        std::string id;
        std::function<void(T)> callbackFuncRecvData;
        std::string currentPort;

    public:
        Commands() : ctx(1), socket(ctx, zmq::socket_type::dealer) {
        }

        explicit Commands(const std::string &idParam, std::function<void(T)> funcRecv)
            : ctx(1), socket(ctx, zmq::socket_type::dealer), id(idParam), callbackFuncRecvData(funcRecv) {
        }

        ~Commands() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        /**
        * @brief Creates connection
        */
        void initCommandQ(const std::string &port) {
            //Create fresh socket
            socket = zmq::socket_t(ctx, zmq::socket_type::dealer);
            currentPort = port;
            socket.set(zmq::sockopt::routing_id, id);
            socket.connect("tcp://127.0.0.1:" + port);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        /**
        * @brief Listens for orders
        */
        void checkMsgs() {
            if (!this->socket) return;

            if (!callbackFuncRecvData) return;
            zmq::message_t payload;
            if (!socket.recv(payload, zmq::recv_flags::dontwait))
                return;
            T data;
            if (!data.ParseFromArray(payload.data(), payload.size()))return;
            callbackFuncRecvData(data);
        }

        /**
        * @brief Throw an exeption to the engine in critical situations
        */
        void sendMsgs(const std::string &text, bool failedToStart) {
            if (!this->socket) return;
            interface::commands::HardwareMsg msg;
            msg.set_errormsg(text);
            failedToStart
                ? msg.set_command(interface::commands::HardwareMsg::FiledToStart)
                : msg.set_command(interface::commands::HardwareMsg::UndefError);
            socket.send(zmq::buffer(msg.SerializeAsString()), zmq::send_flags::none);
        }

        /**
        * @brief Kills communication queue
        */
        void destroyCommandQ() {
            this->socket.close();
            currentPort.clear();
        }

        std::optional<std::string> getCurrentPort() const {
            if (currentPort.empty()) return std::nullopt;
            return currentPort;
        }
    };
}
