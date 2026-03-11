#pragma once
#include <zmq_addon.hpp>
#include "controller.pb.h"
#define MAX_MISSED 3

namespace controller {
    struct ControllerDataStack {
        std::string id;
        float cellActiveArea;
    };
    struct ControllerDataWaterTank {
        std::string id;
    };

    class Controller {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        //Types that can be stored

        std::vector<std::pair<std::string, interface::controller::DataTypes> > messages;
        std::vector<ControllerDataWaterTank> waterTanks;
        std::vector<ControllerDataStack> stacks;

        std::string missedId;
        int missedCount;

        void handshakes();

        //Custom functions
        static float calculateFlow(float cellActiveArea, float cellCurrentDensity);

        static float calculateCurrentDensity(float cellActiveArea, float flowLitersPerSec);

    public:
        Controller();

        ~Controller();

        void initConnection(const std::string &port);

        void sendClock();

        void destroyConnection();
    };
}
