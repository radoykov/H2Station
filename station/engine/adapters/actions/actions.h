#pragma once
#include <thread>
#include <string>
#include <zmq_addon.hpp>
#include "ports/iActions.h"

namespace adapters {
    //Non-inheritable
    class Actions : public ports::IAction {
    private:
        zmq::context_t ctx;
        zmq::socket_t socket;
        float connectionOrBindTime;
        float pollMsgsTime;
        //Bits for error
        bool errorACK;

    public:
        Actions();

        ~Actions() override;

        void initCommunication(const std::string &port);

        void sendData(const std::string &mqId, interface::commands::CommandEnvelope cmd) override;

        //Send data callback
        bool getErrorACKFlag() const override;

        std::string getEmergencyMsg() override;
    };
}
