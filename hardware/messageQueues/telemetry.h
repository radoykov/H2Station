#pragma once
#include <thread>
#include <zmq_addon.hpp>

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
        virtual T getData() = 0;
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

    public:
        Telemetry() : ctx(1), socket(ctx, zmq::socket_type::pub), iobj(nullptr) {
        }


        explicit Telemetry(ITelemetry<T> *obj) : iobj(obj) {
            this->ctx = zmq::context_t(1);
            this->socket = zmq::socket_t(this->ctx, zmq::socket_type::pub);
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
            if (!this->socket) {
                return;
            }
            auto data = iobj->getData();
            std::string msg;
            try {
                data.SerializeToString(&msg);
            } catch (std::exception &e) {
                std::cerr << "Error when serializing data to Telemetry" << e.what() << std::endl;
            }
            socket.send(zmq::buffer(msg), zmq::send_flags::none);
        }

        /**
        * @brief Configure the port and initialize communication
        */
        void startTransmittingTelemetry(const std::string &port) {
            this->socket.connect("tcp://127.0.0.1:" + port);
            //Wait to bind on some port
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        /**
        * @brief Terminates communication
        */
        void stopTransmittingTelemetry() {
            this->socket.close();
        }
    };
}
