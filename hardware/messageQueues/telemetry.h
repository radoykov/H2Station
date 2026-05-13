#pragma once
#include <thread>
#include <zmq_addon.hpp>

#include "timer/timer.h"

namespace messageQueues {
    /**
     * @brief Telemetry interface
     */
    template<typename T>
    class ITelemetry {
    public:
        virtual ~ITelemetry() = default;

        /**
        * @brief Function implemented to returns class data
        */
        virtual T sendTelemetryData() = 0;
    };

    /**
    * @brief Communication class that sends working data to engine continuously
    */
    template<typename T>
    class Telemetry {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        //Obj with function returning data needed
        ITelemetry<T> *iobj;
        std::string currentPort;
        std::string id;

        float connectionOrBindTime;

    public:
        Telemetry() : ctx(1), socket(ctx, zmq::socket_type::pub), iobj(nullptr) {
            auto timer = timer::Timer();
            this->connectionOrBindTime = timer.data->connectionOrBind;
        }


        explicit Telemetry(const std::string &idParam, ITelemetry<T> *obj) : iobj(obj), id(idParam) {
            this->ctx = zmq::context_t(1);
            this->socket = zmq::socket_t(this->ctx, zmq::socket_type::pub);

            auto timer = timer::Timer();
            this->connectionOrBindTime = timer.data->connectionOrBind;
        }

        ~Telemetry() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        /**
        * @brief Sends telemetry data each time the function is invoked.
        */
        void send() {
            if (!this->socket) return;
            auto data = iobj->sendTelemetryData();
            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(data.SerializeAsString()), zmq::send_flags::none);
        }

        /**
        * @brief Configure the port and initialize communication
        */
        void startTransmittingTelemetry(const std::string &port) {
            if (!socket.handle()) {
                socket = zmq::socket_t(ctx, zmq::socket_type::pub);
            }
            currentPort = port;
            this->socket.connect("tcp://127.0.0.1:" + port);
            //Wait to bind on some port
            std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));
        }

        /**
        * @brief Terminates communication
        */
        void stopTransmittingTelemetry() {
            this->socket.close();
            currentPort.clear();
        }

        std::optional<std::string> getCurrentPort() const {
            if (currentPort.empty()) return std::nullopt;
            return currentPort;
        }
    };
}
