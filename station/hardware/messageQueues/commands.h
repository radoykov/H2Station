#pragma once
#include <chrono>
#include <functional>
#include <optional>
#include <string>
#include <thread>
#include <zmq_addon.hpp>

#include "commands.pb.h"
#include "messageQueues/endpoint.h"
#include "timer/timer.h"

namespace messageQueues {
    /**
     * @brief DEALER socket receiving engine commands for one module.
     * @tparam T Protobuf command message of the module
     */
    template<typename T>
    class Commands {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        std::function<void(const T &)> onCommand;
        std::string id;
        std::string currentPort;
        float connectionOrBindTime;

    public:
        Commands(const std::string &idParam, std::function<void(const T &)> commandHandler)
            : ctx(1), socket(ctx, zmq::socket_type::dealer), onCommand(std::move(commandHandler)), id(idParam) {
            const timer::Timer timer;
            connectionOrBindTime = timer.data->connectionOrBind;
        }

        ~Commands() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        /**
        * @brief Connects to the engine command port.
        */
        void initCommandQ(const std::string &port) {
            socket = zmq::socket_t(ctx, zmq::socket_type::dealer);
            currentPort = port;
            socket.set(zmq::sockopt::routing_id, id);
            socket.connect(tcpEndpoint(port));
            std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));
        }

        /**
        * @brief Handles at most one pending command and acknowledges it. Never blocks.
        */
        void checkMsgs() {
            if (!socket || !onCommand) return;

            zmq::message_t payload;
            if (!socket.recv(payload, zmq::recv_flags::dontwait)) return;

            T command;
            if (!command.ParseFromArray(payload.data(), static_cast<int>(payload.size()))) return;
            onCommand(command);

            const interface::commands::ModuleACK ack;
            socket.send(zmq::buffer(ack.SerializeAsString()), zmq::send_flags::none);
        }

        void destroyCommandQ() {
            socket.close();
            currentPort.clear();
        }

        std::optional<std::string> getCurrentPort() const {
            if (currentPort.empty()) return std::nullopt;
            return currentPort;
        }
    };
}
