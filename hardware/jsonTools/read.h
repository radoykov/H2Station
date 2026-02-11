#pragma once
#include <fstream>
#include "../core/config/stackConfig.h"
#include "../fuel/config/waterConfig.h"
#include "nlohmann/json.hpp"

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
* @param path
* @return returns value concerning on the key
*/
template<typename T>
std::unique_ptr<T> read(const char *path) {
    //Open the file Core
    std::ifstream CoreFile(path);
    if (!CoreFile.is_open()) {
        throw std::runtime_error("Could not open station.json");
    }
    nlohmann::json Data;
    try {
        CoreFile >> Data;
    } catch (std::exception &e) {
        throw std::runtime_error(e.what());
    }
    //Close the file
    CoreFile.close();

    //obtain data
    auto data = Data.get<T>();

    return std::make_unique<T>(data);
}
