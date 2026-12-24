#pragma once
#include <memory>
#include <vector>
#include <string>
#include <shared_mutex>
#include <map>
#include "nlohmann/json.hpp"
#include "classes/base/iModule.h"
#include "classes/stack/stack.h"
#include "classes/water/water.h"
#include "classes/h2/h2.h"
#include "classes/o2/o2.h"
#include "classes/cooler/cooler.h"
#include "store/store.h"

namespace software {
    /**
     * @brief The station's module manager: owns every module and is the single
     *        place modules are added, removed, looked up, commanded and
     *        described.
     *
     * The EngineCore loop and the SafetyMonitor sweep share one Station from
     * different threads, and modules can be added or removed at runtime. A
     * shared_mutex keeps the SafetyMonitor out of a vector while it is being
     * reallocated or erased from (add/remove only run on the loop thread).
     *
     * Locking contract:
     *   - readScope()            shared lock; hold it while iterating the typed
     *                            vectors or calling the aggregate getters.
     *   - addFromConfig/remove   take the exclusive lock themselves.
     *   - describe/setParameterById  self-locking entry points (shared).
     *   Do NOT call a self-locking method while already holding readScope():
     *   std::shared_mutex is not recursive.
     */
    class Station {
    private:
        std::vector<std::unique_ptr<Stack> > stacks;
        std::vector<std::unique_ptr<Water> > tanks;
        std::vector<std::unique_ptr<H2> > h2Tanks;
        std::vector<std::unique_ptr<O2> > o2Tanks;
        std::vector<std::unique_ptr<Cooler> > coolers;

        // Store handed to every module; kept so new modules can be built at
        // runtime (addFromConfig) with the same hardware-facing connection.
        std::shared_ptr<store::Store> store;

        // Non-owning id -> module index, rebuilt whenever the set changes. Ordered,
        // so the inventory lists the modules the same way every time.
        std::map<std::string, IModule *> index;

        mutable std::shared_mutex mtx;

        // Rebuild index from the typed vectors. Caller must hold the lock.
        void reindex();

        // Build one module from JSON and register it. Caller holds the lock.
        template<typename Struct, typename Mod>
        bool addTyped(std::vector<std::unique_ptr<Mod> > &vec, const nlohmann::json &cfg);

    public:
        Station();

        /** @brief Provide the store used to construct modules added at runtime. */
        void setStore(std::shared_ptr<store::Store> s);

        void setStacks(std::vector<std::unique_ptr<Stack> > v);

        void setTanks(std::vector<std::unique_ptr<Water> > v);

        void setH2Tanks(std::vector<std::unique_ptr<H2> > v);

        void setO2Tanks(std::vector<std::unique_ptr<O2> > v);

        void setCoolers(std::vector<std::unique_ptr<Cooler> > v);

        // Accessors for engine logic. The caller must be holding readScope().
        std::vector<std::unique_ptr<Stack> > &getStacks();
        std::vector<std::unique_ptr<Water> > &getWaterTanks();
        std::vector<std::unique_ptr<H2> > &getH2Tanks();
        std::vector<std::unique_ptr<O2> > &getO2Tanks();
        std::vector<std::unique_ptr<Cooler> > &getCoolers();

        /** @brief Shared lock to hold while reading/iterating the module set. */
        std::shared_lock<std::shared_mutex> readScope() const;

        /** @brief Build a module of the given type from a JSON config and
         *         register it. False on a duplicate id or a bad config. */
        bool addFromConfig(ModuleType type, const nlohmann::json &cfg);

        /** @brief Safe-stop and drop the module with this id. False if absent. */
        bool removeModule(const std::string &id);

        /** @brief Drive one analog setpoint by id. False if absent/unsupported. */
        bool setParameterById(const std::string &id, Param p, double value);

        /** @brief Snapshot every module's limits + gauges for the cloud feed. */
        std::vector<ModuleDescriptor> describe() const;

        /** @brief True only if every module is within its safety limits — the
         *         same per-module predicates the SafetyMonitor trips on. The
         *         caller must be holding readScope(). */
        bool isSafe() const;

        // Station-wide derived values, aggregated over all modules.
        // The caller must be holding readScope().
        float totalPowerKw() const;

        float totalHydrogenRateKgPerHour() const;

        float averageH2Fill() const;

        float maxStackTemperature() const;
    };
} // namespace software
