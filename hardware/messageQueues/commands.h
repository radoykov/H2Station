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
        std::function<void(T)> callbackFuncRecvData;
        std::string id;
        std::string currentPort;
        float connectionOrBindTime;
        float pollMsgsTime;

    public:
        Commands() : ctx(1), socket(ctx, zmq::socket_type::dealer) {
            auto timer = timer::Timer();
            this->connectionOrBindTime = timer.data->connectionOrBind;
            this->pollMsgsTime = timer.data->pollMsgs;
        }

        explicit Commands(const std::string &idParam, std::function<void(T)> funcRecv)
            : ctx(1), socket(ctx, zmq::socket_type::dealer), callbackFuncRecvData(funcRecv), id(idParam) {
            auto timer = timer::Timer();
            this->connectionOrBindTime = timer.data->connectionOrBind;
            this->pollMsgsTime = timer.data->pollMsgs;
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
            std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));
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
            //Send ACK
            interface::commands::ModuleACK ack;
            socket.send(zmq::buffer(ack.SerializeAsString()), zmq::send_flags::none);
        }

        /**
        * @brief Throw an exeption to the engine in critical situations
        */
        void sendMsgs(const std::string &text) {
            if (!this->socket) return;
            interface::commands::HardwareMsg msg;
            msg.set_errormsg(text);
            socket.send(zmq::buffer(msg.SerializeAsString()), zmq::send_flags::none);

            //Wait for ACK
            int ticks = 0;
            bool recv = false;
            while (ticks < 3 && recv == false) {
                zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
                zmq::message_t payload;
                // Wait up to timeout_ms for a message
                interface::commands::ModuleACK ackRecv;
                if (zmq::poll(items, 1, std::chrono::milliseconds(static_cast<int>(pollMsgsTime))) > 0 && (
                        items[0].revents & ZMQ_POLLIN)) {
                    if (!socket.recv(payload)) sendMsgs(text);
                    if (socket.recv(payload) && ackRecv.ParseFromArray(payload.data(), payload.size())) {
                        recv = true;
                    }
                }
                ticks++;
            }
            //If not true logic
            // if (!recv) {            }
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
