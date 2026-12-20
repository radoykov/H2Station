#pragma once
#include <chrono>
#include <optional>
#include <string>
#include <thread>
#include <zmq_addon.hpp>

#include "messageQueues/endpoint.h"
#include "timer/timer.h"

namespace messageQueues {
    /**
     * @brief Implemented by modules that publish telemetry.
     */
    template<typename T>
    class ITelemetry {
    public:
        virtual ~ITelemetry() = default;

        /**
        * @brief Builds a snapshot of the module state for the engine.
        */
        virtual T makeTelemetry() const = 0;
    };

    /**
    * @brief PUB socket that streams module telemetry to the engine.
    */
    template<typename T>
    class Telemetry {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        const ITelemetry<T> *source;
        std::string currentPort;
        std::string id;
        float connectionOrBindTime;

    public:
        Telemetry(const std::string &idParam, const ITelemetry<T> *sourceParam)
            : ctx(1), socket(ctx, zmq::socket_type::pub), source(sourceParam), id(idParam) {
            const timer::Timer timer;
            connectionOrBindTime = timer.data->connectionOrBind;
        }

        ~Telemetry() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        /**
        * @brief Publishes one telemetry frame: [module id][serialized message].
        */
        void send() {
            if (!socket) return;
            const T data = source->makeTelemetry();
            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(data.SerializeAsString()), zmq::send_flags::none);
        }

        /**
        * @brief Connects to the engine telemetry port.
        */
        void startTransmittingTelemetry(const std::string &port) {
            if (!socket.handle()) {
                socket = zmq::socket_t(ctx, zmq::socket_type::pub);
            }
            currentPort = port;
            socket.connect(tcpEndpoint(port));
            // Give the connection time to settle so the first frames are not dropped
            std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));
        }

        void stopTransmittingTelemetry() {
            socket.close();
            currentPort.clear();
        }

        std::optional<std::string> getCurrentPort() const {
            if (currentPort.empty()) return std::nullopt;
            return currentPort;
        }
    };
}
