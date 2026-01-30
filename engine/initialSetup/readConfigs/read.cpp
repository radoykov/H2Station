#include "./read.h"
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>
#include "exceptions/crucial.h"

std::vector<Composed> read() {
    //Open the file Core
    std::ifstream CoreFile(PATH_CONFIG_STACK);
    if (!CoreFile.is_open()) {
        throw exceptions::Crucial("Could not open stack.json");
    }
    nlohmann::json coreJFile;
    try {
        CoreFile >> coreJFile;
    } catch (std::exception &e) {
        throw exceptions::Crucial(e.what());
    }
    //Close the file
    CoreFile.close();

    std::vector<Composed> structs;

    for (auto &obj: coreJFile.at("stacks")) {
        auto hard = obj.at("hardware").get<hardwareConfig::CellStackStructure>();
        auto soft = obj.at("software").get<softwareConfig::StackStructure>();
        //Allocated in heap

        auto hardPtr = std::make_unique<hardwareConfig::CellStackStructure>(hard);
        auto softPtr = std::make_unique<softwareConfig::StackStructure>(soft);
        auto com = Composed(std::move(hardPtr), std::move(softPtr));

        structs.emplace_back(std::move(com));
    }

    return structs;
}
