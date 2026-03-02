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
        // Only store setter if U is not NoOp
        std::conditional_t<std::is_same_v<U, NoOp>, std::monostate, std::function<void(U)> > callbackFuncReceiveData;

    public:
        Synchronizer() : ctx(1), socket(ctx, zmq::socket_type::dealer) {
        }

        explicit Synchronizer(const std::string &idParam, std::function<T()> funcSend,
                              std::conditional_t<std::is_same_v<U, NoOp>, std::nullptr_t, std::function<void(U)> >
                              funcReceive = nullptr)
            : ctx(1), socket(ctx, zmq::socket_type::dealer), id(idParam), callbackFuncSendData(funcSend) {
            if constexpr (!std::is_same_v<U, NoOp>) {
                callbackFuncReceiveData = funcReceive;
            }
        }

        ~Synchronizer() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        bool initSynchronizer(const std::string &port) {
            socket.set(zmq::sockopt::routing_id, id);
            socket.connect("tcp://127.0.0.1:" + port);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));

            interface::controller::ClockMsg hello;
            socket.send(zmq::buffer("Hello"), zmq::send_flags::none);

            zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
            zmq::message_t payload;
            // Wait up to timeout_ms for a message
            std::string msg;
            if (zmq::poll(items, 1, std::chrono::milliseconds(500)) > 0 && (items[0].revents & ZMQ_POLLIN)) {
                if (!socket.recv(payload)) return false;
                if (payload.to_string().find("Hi") != std::string::npos) return true;
            }
            return false;
        }

        void checkForMsg() {
            //Check for messages
            if (!callbackFuncSendData) return;
            zmq::message_t payload;
            //We need non-blocking flag unless we have pollitem.
            if (!socket.recv(payload, zmq::recv_flags::dontwait))
                return;
            interface::controller::ClockMsg dataClock;
            if (!dataClock.ParseFromArray(payload.data(), payload.size()))return;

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

        void stopSynchronizer() {
            socket.close();
        }
    };
};
