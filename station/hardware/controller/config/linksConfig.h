#pragma once
#include <string>
#include <vector>
#include "nlohmann/json.hpp"

namespace hardwareConfig {
    // Each inner list is one production line whose modules exchange data with each other
    struct LinksStructure {
        std::vector<std::vector<std::string>> modules;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::LinksStructure, modules)
}
