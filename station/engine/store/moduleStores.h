#pragma once
#include <string>
#include "classes/o2/config/oxyConfig.h"
#include "classes/h2/config/hydConfig.h"
#include "classes/cooler/config/coolerConfig.h"
#include "classes/stack/config/stackConfig.h"
#include "classes/water/config/waterConfig.h"

namespace store {
    /**
     * @brief Per-module store interfaces. Each device class depends only on
     *        the slice it needs, not on the concrete Store.
     */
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

        virtual void setHydrogenValve(const std::string &moduleId, float pos) = 0;

        virtual void startHydrogenRefuel(const std::string &moduleId) = 0;

        virtual void stopHydrogenRefuel(const std::string &moduleId) = 0;
    };

    class IOxygenStore {
    public:
        virtual ~IOxygenStore() = default;

        virtual softwareConfig::OxygenData getOxygen(const std::string &moduleId) const = 0;

        virtual void setOxygenValve(const std::string &moduleId, float pos) = 0;

        virtual void startOxygenRefuel(const std::string &moduleId) = 0;

        virtual void stopOxygenRefuel(const std::string &moduleId) = 0;
    };
}
