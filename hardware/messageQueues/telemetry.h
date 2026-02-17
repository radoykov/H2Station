#pragma once
#include <zmq_addon.hpp>
#include <thread>

namespace messageQueues {
    /**
     * @brief Interface for message queues
     */
    template<typename T>
    class ImsgQueue {
    public:
        virtual ~ImsgQueue() = default;

        virtual T getData() = 0;
    };

    template<typename T>
    class telemetry {
    private:
        zmq::socket_t socket;
        zmq::context_t ctx;
        ImsgQueue<T> *iobj;

    public:
        telemetry() : iobj(nullptr) {
        }


        explicit telemetry(ImsgQueue<T> *obj) : iobj(obj) {
            this->ctx = zmq::context_t(1);
            this->socket = zmq::socket_t(this->ctx, zmq::socket_type::pub);
        }

        ~telemetry() {
            socket.close();
            ctx.shutdown();
            ctx.close();
        }

        void send() {
            if (!this->socket) {
                return;
            }
            auto data = iobj->getData();
            std::string msg;
            try {
                data.SerializeToString(&msg);
            } catch (std::exception &e) {
                std::cerr << "Error when serializing data to telemetry" << e.what() << std::endl;
            }
            socket.send(zmq::buffer(msg), zmq::send_flags::none);
        }

        void startTransmittingTelemetry(const std::string &port) {
            this->socket.bind("tcp://127.0.0.1:" + port);
            //Wait to bind on some port
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        void stopTransmittingTelemetry() {
            this->socket.close();
        }
    };
}
