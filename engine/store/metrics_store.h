#pragma once
#include <string>
#include <unordered_map>
#include <atomic>
#include <shared_mutex>
#include "filter.h"
#include "config/cooler.h"
#include "config/h2.h"
#include "config/o2.h"
#include "config/stack.h"
#include "config/water.h"
#include "ports/iMetrics.h"
#include "ports/iActions.h"

namespace store {
    constexpr int aggregationValues = 5;

    class IWaterTankStore {
        softwareConfig::FuelData getFuelTank(const std::string &moduleId) const;

        void setWaterTankFlow(const std::string &moduleId, float flow);
    };

    class ICoolerStore {
        softwareConfig::CoolerData getCooler(const std::string &moduleId) const;

        void setCoolerFlow(const std::string &moduleId, float flow);
    };

    class IStackStore {
        softwareConfig::StackData getStack(const std::string &moduleId) const;

        void setStackCurrentDensity(const std::string &moduleId, float density);
    };

    class IHydrogenStore {
        softwareConfig::HydrogenData getHydrogen(const std::string &moduleId) const;

        void setHydrogenValve(const std::string &moduleId, int pos);

        void startHydrogenRefuel(const std::string &moduleId);

        void stopHydrogenRefuel(const std::string &moduleId);
    };

    class IOxygenStore {
        softwareConfig::OxygenData getOxygen(const std::string &moduleId) const;

        void setOxygenValve(const std::string &moduleId, int pos);

        void startOxygenRefuel(const std::string &moduleId);

        void stopOxygenRefuel(const std::string &moduleId);
    };


    /**
     * @breaf Class using metrics and actions comuincations, storing and arregationg data
     * Mutex is invoked in get functions and in ingest function(there are called all push functions), for work on other thread
     */
    class Store {
    private:
        // Communications
        std::unique_ptr<ports::IMetrics> metricsComn;
        std::unique_ptr<ports::IAction> actionsComn;

        // Stored data
        template<typename T>
        using FieldMap = std::unordered_map<std::string, RollingAvg<T, aggregationValues> >;

        FieldMap<float> fieldsF;
        FieldMap<double> fieldsD;

        mutable std::shared_mutex mtx;

        // Stop flag for run() loop
        std::atomic<bool> running{false};

        void push(const std::string &moduleId, const std::string &field, float value);

        void push(const std::string &moduleId, const std::string &field, double value);

        float get(const std::string &moduleId, const std::string &field, float) const;

        double get(const std::string &moduleId, const std::string &field, double) const;

        void ingest(const std::string &moduleId, const interface::telemetry::TelemetryEnvelope &env);

    public:
        Store() = default;

        explicit Store(std::unique_ptr<ports::IMetrics> metrics, std::unique_ptr<ports::IAction> actions);

        ~Store() = default;

        void run();

        void stop();

        // Read data
        softwareConfig::CoolerData getCooler(const std::string &moduleId) const;

        softwareConfig::FuelData getFuelTank(const std::string &moduleId) const;

        softwareConfig::StackData getStack(const std::string &moduleId) const;

        softwareConfig::HydrogenData getHydrogen(const std::string &moduleId) const;

        softwareConfig::OxygenData getOxygen(const std::string &moduleId) const;

        // Send commands
        void setCoolerFlow(const std::string &moduleId, float flow);

        void setWaterTankFlow(const std::string &moduleId, float flow);

        void setStackCurrentDensity(const std::string &moduleId, float density);

        void setHydrogenValve(const std::string &moduleId, int pos);

        void setOxygenValve(const std::string &moduleId, int pos);

        void startHydrogenRefuel(const std::string &moduleId);

        void stopHydrogenRefuel(const std::string &moduleId);

        void startOxygenRefuel(const std::string &moduleId);

        void stopOxygenRefuel(const std::string &moduleId);
    };
}
