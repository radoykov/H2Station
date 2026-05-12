#pragma once
#include <vector>
#include "config/stack.h"
#include "config/water.h"
#include "config/cooler.h"
#include "config/h2.h"
#include "config/o2.h"

namespace ports
{
    /**
     * @brief Aggregated station configuration returned as a plain value.
     */
    struct StationConfig
    {
        std::vector<softwareConfig::StackStruct>  stacks;
        std::vector<softwareConfig::WaterStruct>  waterTanks;
        std::vector<softwareConfig::CoolerStruct> coolers;
        std::vector<softwareConfig::H2Struct>     h2Tanks;
        std::vector<softwareConfig::O2Struct>     o2Tanks;
    };

    /**
     * @brief Load station configuration from any source.
     */
    class IConfig
    {
    public:
        virtual ~IConfig() = default;
        virtual StationConfig load() const = 0;
    };
}