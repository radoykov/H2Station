#pragma once
#include <zmq_addon.hpp>
#include "controller.pb.h"
#define MAX_MISSED 3

namespace controller {
    class Controller {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        std::vector<std::pair<std::string, interface::controller::ClockData> > messages;
        void handleHandshakes();

    public:
        std::string missedId;
        int missedCount;
        std::vector<std::string> waterTanks, stacks;
        Controller();

        ~Controller();

        void initConnection(const std::string &port);

        void sendClock();

        void destroyConnection();
    };
}
