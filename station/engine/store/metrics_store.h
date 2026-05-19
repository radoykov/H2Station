#pragma once
#include <string>
#include <unordered_map>
#include <atomic>
#include <shared_mutex>
#include "filter.h"
#include "classes/o2/config/oxyConfig.h"
#include "classes/h2/config/hydConfig.h"
#include "classes/cooler/config/coolerConfig.h"
#include "classes/stack/config/stackConfig.h"
#include "classes/water/config/waterConfig.h"
#include "ports/iMetrics.h"
#include "ports/iActions.h"

namespace store {
    constexpr int aggregationValues = 5;

    class IWaterTankStore {
    public:
        virtual ~IWaterTankStore() = default;

        virtual softwareConfig::FuelData getFuelTank(const std::string &moduleId) const = 0;

        virtual void setWaterTankFlow(const std::string &moduleId, float flow) = 0;
    };

    class ICoolerStore {
    public:
        virtual ~ICoolerStore() = default;

        virtual softwareConfig::CoolerData getCooler(const std::string &moduleId) const = 0;

        virtual void setCoolerFlow(const std::string &moduleId, float flow) = 0;
    };

    class IStackStore {
    public:
        virtual ~IStackStore() = default;

        virtual softwareConfig::StackData getStack(const std::string &moduleId) const = 0;

        virtual void setStackCurrentDensity(const std::string &moduleId, float density) = 0;
    };

    class IHydrogenStore {
    public:
        virtual ~IHydrogenStore() = default;

        virtual softwareConfig::HydrogenData getHydrogen(const std::string &moduleId) const = 0;

        virtual void setHydrogenValve(const std::string &moduleId, int pos) = 0;

        virtual void startHydrogenRefuel(const std::string &moduleId) = 0;

        virtual void stopHydrogenRefuel(const std::string &moduleId) = 0;
    };

    class IOxygenStore {
    public:
        virtual ~IOxygenStore() = default;

        virtual softwareConfig::OxygenData getOxygen(const std::string &moduleId) const = 0;

        virtual void setOxygenValve(const std::string &moduleId, int pos) = 0;

        virtual void startOxygenRefuel(const std::string &moduleId) = 0;

        virtual void stopOxygenRefuel(const std::string &moduleId) = 0;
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
