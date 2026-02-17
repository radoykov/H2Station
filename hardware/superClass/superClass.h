#pragma once
#include <string>
#include "messageQueues/telemetry.h"

namespace base {
    /**
    * @brief Abstract base class for all hardware module classes
    * @tparam T Type of configuration
    */
    template<typename T, typename U>
    class SuperClass : public messageQueues::ImsgQueue<U> {
    private:

    protected:
        std::string id;
        int state; //0 or 1 later in
        std::unique_ptr<T> config;
        //Commmunication modules

        //Sinhrolyzer
        //h2Engine1
        //h2Engine2
        U getData() override = 0;

        //between
        void initCommunication(SuperClass *derivedThis) {
            telemetryCommunication = std::make_unique<messageQueues::telemetry<U>>(derivedThis);

        }

    public:
        std::unique_ptr<messageQueues::telemetry<U>> telemetryCommunication;
        SuperClass() : state(0), config(nullptr), telemetryCommunication(nullptr) {
        }

        ~SuperClass() override {
        }

        //Create new names for functions in thread runner
        virtual void updateObj() = 0;
    };
}
