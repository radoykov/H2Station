#pragma once
#include <fstream>
#include <memory>
#include <vector>
#include "composed.h"
#include "nlohmann/json.hpp"
#include "exceptions/crucial.h"

/**
 *@brief Function that retrive data from JSON file
* @tparam T Type of software configuration
* @tparam U Type of hardware configuration
* @param jsonKey Key that referes to data
* @param path
* @return returns value concerning on the key
*/

template<typename T, typename U>
std::vector<Composed<T, U> > read(std::string jsonKey, const char *path) {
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

    std::vector<Composed<T, U> > structs;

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
