#pragma once
#include <string>
#include <unordered_map>
#include <atomic>
#include <mutex>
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
    class Store : public IWaterTankStore,
                  public ICoolerStore,
                  public IStackStore,
                  public IHydrogenStore,
                  public IOxygenStore {
    private:
        // Communications
        std::unique_ptr<ports::IMetrics> metricsComn;
        std::unique_ptr<ports::IAction> actionsComn;

        // Stored data
        template<typename T>
        using FieldMap = std::unordered_map<std::string, RollingAvg<T, aggregationValues> >;

        FieldMap<float> fieldsF;
        FieldMap<double> fieldsD;

        //mutable due to usage in const function
        mutable std::shared_mutex dataMtx;
        // ZMQ sockets are not thread-safe; serializes command sends (EngineCore + SafetyMonitor threads).
        std::mutex commandMtx;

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

        ~Store() override = default;

        void run();

        void stop();

        // Read data
        softwareConfig::CoolerData getCooler(const std::string &moduleId) const override;

        softwareConfig::FuelData getFuelTank(const std::string &moduleId) const override;

        softwareConfig::StackData getStack(const std::string &moduleId) const override;

        softwareConfig::HydrogenData getHydrogen(const std::string &moduleId) const override;

        softwareConfig::OxygenData getOxygen(const std::string &moduleId) const override;

        // Send commands
        void setCoolerFlow(const std::string &moduleId, float flow) override;

        void setWaterTankFlow(const std::string &moduleId, float flow) override;

        void setStackCurrentDensity(const std::string &moduleId, float density) override;

        void setHydrogenValve(const std::string &moduleId, int pos) override;

        void setOxygenValve(const std::string &moduleId, int pos) override;

        void startHydrogenRefuel(const std::string &moduleId) override;

        void stopHydrogenRefuel(const std::string &moduleId) override;

        void startOxygenRefuel(const std::string &moduleId) override;

        void stopOxygenRefuel(const std::string &moduleId) override;
    };
}
