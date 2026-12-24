#pragma once
#include <memory>
#include <string>
#include "iModule.h"
#include "store/moduleStores.h"

namespace software {
    /**
     * @brief Base class for all engine-side software representations.
     *
     * Implements the IModule identity (getId/getName) once for every module;
     * concrete modules supply the type-specific half (type/describe/
     * setParameter/safeStop).
     *
     * @tparam T Config struct
     * @tparam U Store interface
     */
    template<typename T, typename U>
    class Base : public IModule {
    protected:
        std::unique_ptr<T> props;
        std::shared_ptr<U> store;

    public:
        Base(std::unique_ptr<T> cfg, std::shared_ptr<U> st)
            : props(std::move(cfg)), store(std::move(st)) {
        }

        ~Base() override = default;

        const std::string &getId() const override { return props->mqId; }

        std::string getName() const override { return props->name; }

        bool isOnline() const override { return store->getLink(getId()) == store::ModuleLink::Online; }

        bool isLost() const override { return store->getLink(getId()) == store::ModuleLink::Lost; }

    protected:
        /** @brief The module's full config (every limit) as JSON, straight from
         *         the config struct's NLOHMANN_DEFINE_TYPE — no duplicated list. */
        nlohmann::json configJson() const { return nlohmann::json(*props); }
    };
}
