#pragma once
#include <zmq_addon.hpp>
#include "controller.pb.h"
#include "config/links.h"
#define MAX_MISSED 3

namespace controller {
    //Active area already received in handshake
    struct ControllerDataStack {
        std::string id;
        float cellActiveArea;
    };

    struct ControllerDataOtherModules {
        std::string id;
    };

    class Controller {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;

        std::unique_ptr<hardwareConfig::LinksStructure> links;
        std::vector<std::pair<std::string, interface::controller::DataTypesIn> > messages;

        std::vector<ControllerDataStack> stacks;
        std::vector<ControllerDataOtherModules> waterTanks;
        std::vector<ControllerDataOtherModules> coolers;
        std::vector<ControllerDataOtherModules> h2Tanks;
        std::vector<ControllerDataOtherModules> o2Tanks;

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

        static float calculateWaterFlow(float cellActiveArea, float cellCurrentDensity);

        static float calculateH2Flow(float area, float currentDensity);

        static float calculateO2Flow(float area, float currentDensity);

    public:
        explicit Controller(std::unique_ptr<hardwareConfig::LinksStructure> links);

        ~Controller();

        void initConnection(const std::string &port);

        void sendClock();

        void destroyConnection();
    };
}
