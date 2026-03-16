#pragma once
#include <thread>
#include <zmq_addon.hpp>
#include "controller.pb.h"

namespace messageQueues {
    /**
     * @brief Template class managing data transfer between hardware classes
     * @tparam T Type of function that returns data
     * @tparam U Type of argument passed to setter function
     */
    template<typename T, typename U>
    class Synchronizer {
    private:
        //Always ctx have to be initialized first
        zmq::context_t ctx;
        zmq::socket_t socket;

        std::string id;
        std::function<T()> callbackFuncSendData;
        std::function<void(int millsecUpdate)> callbackUpdateFunc;
        std::function<void(U)> callbackFuncReceiveData;
        std::string currentPort;
        float connectionOrBindTime;
        float pollMsgsTime;

    public:
        Synchronizer() : ctx(1), socket(ctx, zmq::socket_type::dealer) {
            auto timer = timer::Timer();
            this->connectionOrBindTime = timer.data->connectionOrBind;
            this->pollMsgsTime = timer.data->pollMsgs;
        }

        explicit Synchronizer(const std::string &idParam, std::function<void(int)> updateFunc,
                              std::function<T()> funcSend,
                              std::function<void(U)> funcReceive)
            : ctx(1), socket(ctx, zmq::socket_type::dealer), id(idParam), callbackFuncSendData(funcSend),
              callbackUpdateFunc(updateFunc) {
            callbackFuncReceiveData = funcReceive;
            auto timer = timer::Timer();
            this->connectionOrBindTime = timer.data->connectionOrBind;
            this->pollMsgsTime = timer.data->pollMsgs;
        }

        ~Synchronizer() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        /**
        * @brief Configure the port and initialize communication
        */
        bool initSynchronizer(const std::string &port, float cellActiveArea = 0) {
            //Create fresh socket
            socket = zmq::socket_t(ctx, zmq::socket_type::dealer);
            currentPort = port;
            socket.set(zmq::sockopt::routing_id, id);
            socket.connect("tcp://127.0.0.1:" + port);
            std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));

            interface::controller::HandshakeMsg hello;
            hello.set_type(interface::controller::HandshakeMsg::Hello);
            hello.set_cellactivearea(cellActiveArea);
            socket.send(zmq::buffer(hello.SerializeAsString()), zmq::send_flags::none);

            zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
            zmq::message_t payload;
            // Wait up to timeout_ms for a message
            interface::controller::HandshakeMsg msg;
            if (zmq::poll(items, 1, std::chrono::milliseconds(static_cast<int>(pollMsgsTime))) > 0 && (
                    items[0].revents & ZMQ_POLLIN)) {
                if (!socket.recv(payload)) return false;
                if (msg.ParseFromArray(payload.data(), payload.size()) && msg.type() ==
                    interface::controller::HandshakeMsg::ACK)
                    return true;
            }
            return false;
        }

        /**
        * @brief Listens for clock and do what needed
        */
        void checkForMsg(int millsecUpdate) {
            if (!this->socket) return;
            //Check for messages
            if (!callbackFuncSendData) return;
            zmq::message_t payload;
            //We need non-blocking flag unless we have pollitem.
            if (!socket.recv(payload, zmq::recv_flags::dontwait))
                return;
            interface::controller::Clock dataClock;
            if (!dataClock.ParseFromArray(payload.data(), payload.size())) return;
            //Update obj
            callbackUpdateFunc(millsecUpdate);

            //Send data
            auto funcData = callbackFuncSendData();
            socket.send(zmq::buffer(funcData.SerializeAsString()), zmq::send_flags::none);

            //Resive data
            zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
            // Wait up to timeout_ms for a message
            if (zmq::poll(items, 1, std::chrono::milliseconds(static_cast<int>(pollMsgsTime))) > 0 && (
                    items[0].revents & ZMQ_POLLIN)) {
                U data;
                if (!socket.recv(payload)) return;
                data.ParseFromArray(payload.data(), payload.size());
                callbackFuncReceiveData(data);
            }
        }

        /**
        * @brief Pause communication
        */
        void stopSynchronizer() {
            this->socket.close();
            currentPort.clear();
        }

        std::optional<std::string> getCurrentPort() const {
            if (currentPort.empty()) return std::nullopt;
            return currentPort;
        }
    };
};
