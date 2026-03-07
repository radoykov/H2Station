#pragma once
#include "./update.h"
#include "./messageQueues/Telemetry.h"
#include "messageQueues/commands.h"
#include "messageQueues/synchronizer.h"

namespace base {
    /**
    * @brief Abstract base class for all hardware module classes.
    *
    * @tparam T  [Config] Configuration type.
    * @tparam U  [Telemetry] Return type of data for telemetry communication.
    * @tparam V  [Command Queue] Data type returned.
    * @tparam W  [Synchronizer] Function return data type.
    * @tparam X  [Synchronizer] Argument type to setter function.
    */
    template<typename T, typename U, typename V, typename W, typename X = messageQueues::NoOp>
    class SuperClass : public update::IUpdate, messageQueues::ITelemetry<U> {
    private:

    protected:
        bool status; //working
        std::unique_ptr<T> config;

        //Change visibility
        //Telemetry
        U getData() override = 0;

        //Update
        void updateObj() override = 0;

    public:
        //Telemetry module
        messageQueues::Telemetry<U> telemetry;
        //Synchronizer module
        messageQueues::Synchronizer<W, X> sync;
        //Cammand queue
        messageQueues::Commands<V> commands;


        SuperClass()
            : status(false) {
        }

        //Connecting children classes with msgQ modules
        //Function set is not mandatory to be passed
        SuperClass(std::unique_ptr<T> configP, SuperClass *derivedThis,
                   std::function<void(V)> funcComnSet,
                   std::function<W()> funcGet,
                   std::conditional_t<std::is_same_v<X, messageQueues::NoOp>, std::nullptr_t, std::function<void(X)> >
                   funcSet = nullptr)
            : status(false),
              config(std::move(configP)),
              telemetry(derivedThis),
              sync(config->mqId, [this]() { updateObj(); }, funcGet, funcSet),
              commands(config->mqId, funcComnSet) {
        }

        int getStatus() {
            return this->status;
        }

        void setStatus(int state) {
            this->status = state;
        }
    };
};
