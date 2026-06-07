#pragma once
#include "nlohmann/json.hpp"

//Absolutly identical in each module NON-repeatable
namespace hardwareConfig {
    struct LinksStructure {
        std::vector<std::string> module1;
        std::vector<std::string> module2;
    };
    //When inserted new module add here the module
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::LinksStructure, module1, module2);
}
// mqId name_number_subModule