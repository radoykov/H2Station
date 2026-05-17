#pragma once
#include <vector>
#include "classes/water/config/waterConfig.h"
#include "classes/cooler/config/coolerConfig.h"
#include "classes/stack/config/stackConfig.h"
#include "classes/h2/config/hydConfig.h"
#include "classes/o2/config/oxyConfig.h"

namespace ports {
    /**
     * @brief Aggregated station configuration returned as a plain value.
     */
    struct StationConfig {
        std::vector<softwareConfig::StackStruct> stacks;
        std::vector<softwareConfig::WaterStruct> waterTanks;
        std::vector<softwareConfig::CoolerStruct> coolers;
        std::vector<softwareConfig::H2Struct> h2Tanks;
        std::vector<softwareConfig::O2Struct> o2Tanks;
    };

    /**
     * @brief Load station configuration from any source.
     */
    class IConfig {
    public:
        virtual ~IConfig() = default;

        virtual StationConfig load() const = 0;
    };
}
