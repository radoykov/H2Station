#pragma once
#include "./update.h"
#include "./messageQueues/Telemetry.h"
#include "messageQueues/synchronizer.h"

namespace base {
    // A dummy type to represent "no setter"
    /**
  * @brief Abstract base class for all hardware module classes
  *  Super class
  * @tparam T Type of configuration
  * Telemetry
  * @tparam U Return type of data for telemetry communication
  * Synchronizer
  * @tparam V Function returns data type
  * @tparam W Argument type to setter function
  */
    template<typename T, typename U, typename V, typename W = messageQueues::NoOp>
    class SuperClass : public update::IUpdate, messageQueues::ITelemetry<U> {
    private:

    protected:
        int statePct; //in percentage
        std::unique_ptr<T> config;

        //Change visibility
        //Telemetry
        U getData() override = 0;

        //Update
        void updateObj() override = 0;

    public:
        //Telemetry module
        messageQueues::Telemetry<U> telemetryCommunication;
        //Update module
        update::Update update;
        //Synchronizer module
        messageQueues::Synchronizer<V, W> sync;


        SuperClass()
            : statePct(0) {
        }

        //Connecting children classes with msgQ modules
        //Function set is not mandatory to be passed
        SuperClass(std::unique_ptr<T> configP, SuperClass *derivedThis, std::function<V()> funcGet,
                   std::conditional_t<std::is_same_v<W, messageQueues::NoOp>, std::nullptr_t, std::function<void(W)> >
                   funcSet = nullptr)
            : statePct(0),
              config(std::move(configP)),
              telemetryCommunication(derivedThis),
              sync(config->mqId, funcGet, funcSet) {
        }

        int getState() {
            return this->statePct;
        }
        void setState(int state) {
            this->statePct = state;
        }
    };
};
