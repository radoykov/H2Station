#pragma once
#include <chrono>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <zmq_addon.hpp>
#include "controller.pb.h"
#include "config/linksConfig.h"

namespace controller {
    // Declaration order is the order modules are clocked in.
    enum class ModuleKind { Stack, Water, Cooler, Oxygen, Hydrogen };

    struct ModuleEntry {
        std::string id;
        ModuleKind kind;
        // Reported by stacks in the handshake, summed over all cells; needed for the gas and water flows
        float cellActiveArea = 0.0f;
    };

    /**
     * @brief Simulated physical plant: ticks every module and exchanges the quantities that link them
     * (water flow, produced gas, coolant and stack temperatures).
     */
    class Controller {
    private:
        // A module that misses this many consecutive ticks is dropped
        static constexpr int kMaxMissedTicks = 3;

        zmq::context_t ctx;
        zmq::socket_t socket;

        std::unique_ptr<hardwareConfig::LinksStructure> links;
        std::vector<std::pair<std::string, interface::controller::DataTypesIn>> messages;

        // Registered modules, grouped by kind
        std::vector<ModuleEntry> modules;

        std::string missedId;
        int missedCount = 0;
        float connectionOrBindTime;
        float pollMsgsTime;

        void handshakes();

        std::chrono::milliseconds handshakeTimeout() const;

        // False when the payload is not a Hello
        bool answerHello(const std::string &id, const zmq::message_t &payload);

        bool registerModule(const std::string &id, float cellActiveArea);

        void recvMessages(std::size_t expected);

        bool storeMessage(const std::string &id, const zmq::message_t &payload);

        void trackMissingModules(std::size_t expected);

        std::string findMissing() const;

        void eraseModule(const std::string &id);

        void sendMessages();

        void processModule(const std::vector<std::string> &module);

        void sendClockTo(const std::string &id);

        void sendTo(const std::string &id, const google::protobuf::Message &msg);

        const interface::controller::DataTypesIn *findMessage(const std::string &id) const;

        const ModuleEntry *findModule(const std::string &id) const;

        static float calculateWaterFlow(float cellAmperes);

        static float calculateH2Flow(float cellAmperes);

        static float calculateO2Flow(float cellAmperes);

    public:
        explicit Controller(std::unique_ptr<hardwareConfig::LinksStructure> links);

        ~Controller();

        void initConnection(const std::string &port);

        /**
         * @brief One simulation tick: register new modules, clock everyone, collect and answer.
         */
        void sendClock();

        void destroyConnection();
    };
}
