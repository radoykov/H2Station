#include <fstream>
#include <iostream>
#include <string>
#include "../hal/istack.h"
#include "../hardware/core/stack.h"
#include "nlohmann/json.hpp"

void setup() {
    //Open the file Core
    std::ifstream CoreFile(CONFIG_PATH_CORE);
    if (!CoreFile.is_open()) {
        throw std::runtime_error("Could not open core.json");
    }

    nlohmann::json coreJFile;
    try {
        CoreFile >> coreJFile;
    } catch (std::exception &e) {
        std::cerr << e.what() << std::endl;
    }
    //Close the file
    CoreFile.close();

    //declarating variables
    std::vector<interface::ICellStack * > stacks;
    for (auto &obj: coreJFile.at("stacks")) {
       stacks.push_back(new hardware::CellStack(obj.at("name").get<std::string>(), obj.at("cellActiveArea").get<int>(), obj.at("cellCount").get<int>()));
    }
}
