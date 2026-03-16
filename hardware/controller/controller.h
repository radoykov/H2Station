#pragma once
#include <zmq_addon.hpp>
#include "controller.pb.h"
#include "config/links.h"
#define MAX_MISSED 3

namespace controller {
    struct ControllerDataStack {
        std::string id;
        float cellActiveArea;
    };

    struct ControllerDataWaterTank {
        std::string id;
    };

    struct ControllerDataCooler {
        std::string id;
    };

    class Controller {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        std::unique_ptr<hardwareConfig::LinksStructure> links;
        std::vector<std::pair<std::string, interface::controller::DataTypesIn> > messages;
        std::vector<ControllerDataWaterTank> waterTanks;
        std::vector<ControllerDataStack> stacks;
        std::vector<ControllerDataCooler> coolers;


        std::string missedId;
        int missedCount;
        float connectionOrBindTime;
        float pollMsgsTime;


        void handshakes();

        template<typename T>
        std::string findMissing(const std::vector<T> &ids);

        void recvMessages(int msgsCount);

        void checkForRedundancy(int msgsCount);

        void sendMessages();
        void processModule(const std::vector<std::string> &module);

        void sendClockTo(const std::string &id);

        template<typename T>
        static bool containsId(const std::vector<T> &vec, const std::string &id);

        template<typename T>
        static std::vector<T>::iterator findId(std::vector<T> &vec, const std::string &id);

        template<typename T>
        static void eraseId(std::vector<T> &vec, const std::string &id);

        static float calculateFlow(float cellActiveArea, float cellCurrentDensity);

    public:
        explicit Controller(std::unique_ptr<hardwareConfig::LinksStructure> links);

        ~Controller();

        void initConnection(const std::string &port);

        void sendClock();

        void destroyConnection();
    };
}
