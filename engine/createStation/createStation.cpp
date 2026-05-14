#include "createStation.h"
#include "../classes/stack/stack.h"
#include "../classes/water/water.h"
#include "../classes/cooler/cooler.h"
#include "../classes/h2/h2.h"
#include "../classes/o2/o2.h"
#include "nlohmann/json.hpp"
#include <fstream>
#include <stdexcept>

template<typename T, typename U>
std::vector<std::unique_ptr<U> > buildDevices(const std::string &jsonKey, const char *path,
                                              std::shared_ptr<store::Store> store) {
    std::ifstream file(path);
    if (!file.is_open())
        throw std::runtime_error(std::string("Cannot open: ") + path);

    nlohmann::json j;
    file >> j;

    std::vector<std::unique_ptr<U> > result;

    for (auto &entry: j.at(jsonKey)) {
        auto cfg = std::make_unique<T>(entry.get<T>());
        result.emplace_back(std::make_unique<U>(std::move(cfg), store));
    }

    return result;
}

std::unique_ptr<software::Station> createStation(const std::shared_ptr<store::Store> &store) {
    auto station = std::make_unique<software::Station>();

    station->setStacks(
        buildDevices<softwareConfig::StackStruct, software::Stack>
        ("stacks", PATH_CONFIG, store));

    station->setTanks(
        buildDevices<softwareConfig::WaterStruct, software::Water>
        ("waterTanks", PATH_CONFIG, store));

    station->setCoolers(
        buildDevices<softwareConfig::CoolerStruct, software::Cooler>
        ("coolers", PATH_CONFIG, store));

    station->setH2Tanks(
        buildDevices<softwareConfig::H2Struct, software::H2>
        ("h2Tanks", PATH_CONFIG, store));

    station->setO2Tanks(
        buildDevices<softwareConfig::O2Struct, software::O2>
        ("o2Tanks", PATH_CONFIG, store));

    return station;
}
