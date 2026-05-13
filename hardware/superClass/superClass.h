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
    *            [Command Queue] Integrated into the communication.
    * @tparam W  [Synchronizer] Function return data type.
    * @tparam X  [Synchronizer] Argument type to setter function.
    */
    template<typename T, typename U, typename V, typename W, typename X>
    class SuperClass : public update::IUpdate, messageQueues::ITelemetry<U> {
    private:

    protected:
        std::unique_ptr<T> config;

        //Change visibility
        //Telemetry
        U sendTelemetryData() override = 0;

        //Update
        void updateObj(int millsecUpdate) override = 0;

    public:
        //Telemetry module
        messageQueues::Telemetry<U> telemetry;
        //Synchronizer module
        messageQueues::Synchronizer<W, X> sync;
        //Cammand queue
        messageQueues::Commands<V> commands;


        SuperClass() {
        }

        //Connecting children classes with msgQ modules
        //Function set is not mandatory to be passed
        SuperClass(std::unique_ptr<T> configP, SuperClass *derivedThis, std::function<void(V)> funcComnSet,
                   std::function<W()> funcSyncGet,
                   std::function<void(X)> funcSyncSet)
            : config(std::move(configP)), telemetry(config->mqId, derivedThis),
              sync(config->mqId, [this](int millsecUpdate) { updateObj(millsecUpdate); }, funcSyncGet, funcSyncSet),
              commands(config->mqId, funcComnSet) {
        }
    };
};
