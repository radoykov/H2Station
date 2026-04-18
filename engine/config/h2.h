#pragma once
#include "nlohmann/json.hpp"

namespace softwareConfig
{
    struct H2Struct
    {
        std::string name;
        std::string mqId;
        int min_outer_pressure;
        int max_outer_pressure;
        int min_inner_pressure;
        int max_inner_pressur;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::H2Struct, name, mqId, min_outer_pressure, max_outer_pressure,
                                       min_inner_pressure, max_inner_pressur)
}
