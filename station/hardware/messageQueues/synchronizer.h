#pragma once
#include <algorithm>
#include <chrono>
#include <functional>
#include <optional>
#include <string>
#include <thread>
#include <zmq_addon.hpp>

#include "controller.pb.h"
#include "messageQueues/endpoint.h"
#include "timer/timer.h"

namespace messageQueues {
    /**
     * @brief DEALER socket that exchanges physical quantities with the controller on every clock tick.
     * @tparam Out Message the module sends to the controller
     * @tparam In  Message the controller sends back to the module
     */
    template<typename Out, typename In>
    class Synchronizer {
    private:
        // The context must be constructed before the socket
        zmq::context_t ctx;
        zmq::socket_t socket;

        std::string id;
        std::function<void(int elapsedMs)> onTick;
        std::function<Out()> makeOutput;
        std::function<void(const In &)> onInput;
        std::string currentPort;
        float connectionOrBindTime;
        float pollMsgsTime;
        // Simulation speed multiplier applied to the physics time step only
        double speedFactor;

        // Longest simulated time a single update may cover; a sped-up tick is split into steps of this size
        // so feedback inside a module (e.g. cell voltage vs stack temperature) stays accurate
        static constexpr int kMaxStepMs = 1000;

        void advanceSimulation(int simulatedMs) {
            while (simulatedMs > 0) {
                const int stepMs = std::min(simulatedMs, kMaxStepMs);
                onTick(stepMs);
                simulatedMs -= stepMs;
            }
        }

        bool waitForMessage(zmq::message_t &payload) {
            zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
            const auto timeout = std::chrono::milliseconds(static_cast<int>(pollMsgsTime));
            if (zmq::poll(items, 1, timeout) <= 0 || !(items[0].revents & ZMQ_POLLIN)) return false;
            return static_cast<bool>(socket.recv(payload, zmq::recv_flags::none));
        }

    public:
        Synchronizer(const std::string &idParam, std::function<void(int)> tickHandler,
                     std::function<Out()> outputBuilder, std::function<void(const In &)> inputHandler)
            : ctx(1), socket(ctx, zmq::socket_type::dealer), id(idParam), onTick(std::move(tickHandler)),
              makeOutput(std::move(outputBuilder)), onInput(std::move(inputHandler)) {
            const timer::Timer timer;
            connectionOrBindTime = timer.data->connectionOrBind;
            pollMsgsTime = timer.data->pollMsgs;
            speedFactor = timer.data->speedFactor;
        }

        ~Synchronizer() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        /**
        * @brief Connects to the controller and performs the Hello/ACK handshake.
        * @param cellActiveArea Reported only by stacks; the controller needs it for flow calculations
        * @return true when the controller acknowledged the module
        */
        bool initSynchronizer(const std::string &port, float cellActiveArea = 0.0f) {
            socket = zmq::socket_t(ctx, zmq::socket_type::dealer);
            currentPort = port;
            socket.set(zmq::sockopt::routing_id, id);
            socket.connect(tcpEndpoint(port));
            std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));

            interface::controller::HandshakeMsg hello;
            hello.set_type(interface::controller::HandshakeMsg::Hello);
            hello.set_cellactivearea(cellActiveArea);
            socket.send(zmq::buffer(hello.SerializeAsString()), zmq::send_flags::none);

            zmq::message_t payload;
            if (!waitForMessage(payload)) return false;

            interface::controller::HandshakeMsg reply;
            return reply.ParseFromArray(payload.data(), static_cast<int>(payload.size())) &&
                   reply.type() == interface::controller::HandshakeMsg::ACK;
        }

        /**
        * @brief On a controller clock: advances the simulation, sends our data and applies the reply.
        */
        void checkForMsg(int elapsedMs) {
            if (!socket || !makeOutput) return;

            zmq::message_t payload;
            if (!socket.recv(payload, zmq::recv_flags::dontwait)) return;

            interface::controller::Clock clock;
            if (!clock.ParseFromArray(payload.data(), static_cast<int>(payload.size()))) return;

            advanceSimulation(static_cast<int>(elapsedMs * speedFactor));

            const Out output = makeOutput();
            socket.send(zmq::buffer(output.SerializeAsString()), zmq::send_flags::none);

            if (!waitForMessage(payload)) return;
            In input;
            if (input.ParseFromArray(payload.data(), static_cast<int>(payload.size()))) {
                onInput(input);
            }
        }

        void stopSynchronizer() {
            socket.close();
            currentPort.clear();
        }

        std::optional<std::string> getCurrentPort() const {
            if (currentPort.empty()) return std::nullopt;
            return currentPort;
        }
    };
}
