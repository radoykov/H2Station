#pragma once
#include <fstream>
#include <memory>
#include <vector>
#include "composed.h"
#include "../nlohmann/json.hpp"
#include "config/stack.h"
#include "config/water.h"
#include "config/initial/stack.h"
#include "config/initial/water.h"
#include "exceptions/crucial.h"
//Have to be in one file for the sake of template visibility
namespace softwareConfig {
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::StackStruct, name)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(softwareConfig::WaterStruct, name)
};

namespace hardwareConfig {
    // Stack
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::CellStackStructure, cellCount, cellActiveArea,
                                       thermoneutralVoltage, thermalCapacitance, thermalResistance, coolantTemperature,
                                       min_operating_temperature, max_operating_temperature)

    // Water tank
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(hardwareConfig::WaterStructure, cellActiveArea)
};

/**
 *@brief Function that retrive data from JSON file
* @tparam T Type of software configuration
* @tparam U Type of hardware configuration
* @param jsonKey Key that referes to data
* @param path
* @return returns value concerning on the key
*/
template<typename T, typename U>
std::vector<Composed<T, U> > read(std::string jsonKey, const char* path){
    //Open the file Core
    std::ifstream CoreFile(path);
    if (!CoreFile.is_open()) {
        throw exceptions::Crucial("Could not open station.json");
    }
    nlohmann::json jData;
    try {
        nlohmann::json coreJFile;
        CoreFile >> coreJFile;
        jData = coreJFile.at(jsonKey);
    } catch (std::exception &e) {
        throw exceptions::Crucial(e.what());
    }
    //Close the file
    CoreFile.close();

    std::vector<Composed<T, U>> structs;

    for (auto &obj: jData) {
        //obtain data
        auto soft = obj.at("software").get<T>();
        auto hard = obj.at("hardware").get<U>();

        //Allocate in heap
        auto softPtr = std::make_unique<T>(soft);
        auto hardPtr = std::make_unique<U>(hard);

        auto com = Composed<T, U>(std::move(softPtr), std::move(hardPtr));

        structs.emplace_back(std::move(com));
    }

    return structs;
}