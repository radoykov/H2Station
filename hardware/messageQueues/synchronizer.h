#pragma once
#include <thread>
#include <zmq_addon.hpp>
#include "controller.pb.h"

namespace messageQueues {
    struct NoOp {
    };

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
        std::function<void()> callbackUpdateFunc;
        // Only store setter if U is not NoOp
        std::conditional_t<std::is_same_v<U, NoOp>, std::monostate, std::function<void(U)> > callbackFuncReceiveData;
        std::string currentPort;

    public:
        Synchronizer() : ctx(1), socket(ctx, zmq::socket_type::dealer) {
        }

        explicit Synchronizer(const std::string &idParam, std::function<void()> updateFunc, std::function<T()> funcSend,
                              std::conditional_t<std::is_same_v<U, NoOp>, std::nullptr_t, std::function<void(U)> >
                              funcReceive = nullptr)
            : ctx(1), socket(ctx, zmq::socket_type::dealer), id(idParam), callbackFuncSendData(funcSend),
              callbackUpdateFunc(updateFunc) {
            if constexpr (!std::is_same_v<U, NoOp>) {
                callbackFuncReceiveData = funcReceive;
            }
        }

        ~Synchronizer() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        /**
        * @brief Configure the port and initialize communication
        */
        bool initSynchronizer(const std::string &port) {
            //Create fresh socket
            socket = zmq::socket_t(ctx, zmq::socket_type::dealer);
            currentPort = port;
            socket.set(zmq::sockopt::routing_id, id);
            socket.connect("tcp://127.0.0.1:" + port);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));

            interface::controller::HandshakeMsg hello;
            hello.set_type(interface::controller::HandshakeMsg::Hello);
            socket.send(zmq::buffer(hello.SerializeAsString()), zmq::send_flags::none);

            zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
            zmq::message_t payload;
            // Wait up to timeout_ms for a message
            interface::controller::HandshakeMsg msg;
            if (zmq::poll(items, 1, std::chrono::milliseconds(500)) > 0 && (items[0].revents & ZMQ_POLLIN)) {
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
        void checkForMsg() {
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
            callbackUpdateFunc();

            //Send data
            auto funcData = callbackFuncSendData();
            socket.send(zmq::buffer(funcData.SerializeAsString()), zmq::send_flags::none);

            //Resive data
            if constexpr (!std::is_same_v<U, NoOp>) {
                zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
                // Wait up to timeout_ms for a message
                if (zmq::poll(items, 1, std::chrono::milliseconds(500)) > 0 && (items[0].revents & ZMQ_POLLIN)) {
                    U data;
                    if (!socket.recv(payload)) return;
                    data.ParseFromArray(payload.data(), payload.size());
                    callbackFuncReceiveData(data);
                }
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
