#pragma once
#include <string>
#include <unordered_map>
#include <atomic>
#include <chrono>
#include <memory>
#include <shared_mutex>
#include "filter.h"
#include "moduleStores.h"
#include "classes/o2/config/oxyConfig.h"
#include "classes/h2/config/hydConfig.h"
#include "classes/cooler/config/coolerConfig.h"
#include "classes/stack/config/stackConfig.h"
#include "classes/water/config/waterConfig.h"
#include "ports/iHardwareMetrics.h"

namespace store {
    constexpr int aggregationValues = 5;

    /**
     * @brief Receives telemetry from the metrics port and aggregates it into
     *        rolling averages per module field. run() is the blocking receive
     *        loop (own thread); the typed getters translate the aggregated
     *        fields back into domain structs for the module classes.
     */
    class TelemetryCache {
    private:
        std::unique_ptr<ports::IHardwareMetrics> metricsComn;

        // Keyed by "<moduleId>::<field>".
        template<typename T>
        using FieldMap = std::unordered_map<std::string, RollingAvg<T, aggregationValues> >;

        FieldMap<float> fieldsF;
        FieldMap<double> fieldsD;

        std::unordered_map<std::string, std::chrono::steady_clock::time_point> lastSeen;

        mutable std::shared_mutex dataMtx;

        std::atomic<bool> running{false};

        void push(const std::string &moduleId, const std::string &field, float value);

        void push(const std::string &moduleId, const std::string &field, double value);

        float get(const std::string &moduleId, const std::string &field, float) const;

        double get(const std::string &moduleId, const std::string &field, double) const;

        void ingest(const std::string &moduleId, const interface::telemetry::TelemetryEnvelope &env);

    public:
        explicit TelemetryCache(std::unique_ptr<ports::IHardwareMetrics> metrics);

        void run();

        void stop();

        ModuleLink getLink(const std::string &moduleId) const;

        softwareConfig::CoolerData getCooler(const std::string &moduleId) const;

        softwareConfig::FuelData getFuelTank(const std::string &moduleId) const;

        softwareConfig::StackData getStack(const std::string &moduleId) const;

        softwareConfig::HydrogenData getHydrogen(const std::string &moduleId) const;

        softwareConfig::OxygenData getOxygen(const std::string &moduleId) const;
    };
}
