#pragma once
#include <zmq_addon.hpp>
#include "controller.pb.h"
#define MAX_MISSED 3

namespace controller {
    class Controller {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        //Types that can be stored

        std::vector<std::pair<std::string, interface::controller::DataTypes> > messages;
        std::vector<std::string> waterTanks, stacks;

        std::string missedId;
        int missedCount;

        void handshakes();

    public:
        Controller();

        ~Controller();

        void initConnection(const std::string &port);

        void sendClock();

        void destroyConnection();
    };
}
