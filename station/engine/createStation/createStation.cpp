#include "createStation.h"
#include "classes/stack/stack.h"
#include "classes/water/water.h"
#include "classes/cooler/cooler.h"
#include "classes/h2/h2.h"
#include "classes/o2/o2.h"
#include "core/configValidate.h"
#include "core/logger.h"
#include "nlohmann/json.hpp"
#include <fstream>
#include <stdexcept>
#include <filesystem>

namespace {
    template<typename T, typename U>
    std::vector<std::unique_ptr<U> > buildDevices(const char *dirPath, std::shared_ptr<store::Store> store) {
        std::vector<std::unique_ptr<U> > result;

        for (const auto &entry: std::filesystem::directory_iterator(dirPath)) {
            if (entry.path().extension() != ".json") continue;

            std::ifstream file(entry.path());
            if (!file.is_open())
                throw std::runtime_error("Cannot open: " + entry.path().string());

            nlohmann::json j;
            file >> j;

            auto cfg = std::make_unique<T>(j.get<T>());
            config::validate(*cfg);
            core::log::info("loaded config: {} ({})", cfg->name, entry.path().filename().string());
            result.emplace_back(std::make_unique<U>(std::move(cfg), store));
        }

        return result;
    }
}

std::unique_ptr<software::Station> createStation(const std::shared_ptr<store::Store> &store) {
    auto station = std::make_unique<software::Station>();

    // Kept so modules added at runtime share the same hardware connection.
    station->setStore(store);

    station->setStacks(buildDevices<softwareConfig::StackStruct, software::Stack>(PATH_STACK_CONFIG, store));
    station->setTanks(buildDevices<softwareConfig::WaterStruct, software::Water>(PATH_WATER_CONFIG, store));
    station->setCoolers(buildDevices<softwareConfig::CoolerStruct, software::Cooler>(PATH_COOLER_CONFIG, store));
    station->setH2Tanks(buildDevices<softwareConfig::H2Struct, software::H2>(PATH_H2_CONFIG, store));
    station->setO2Tanks(buildDevices<softwareConfig::O2Struct, software::O2>(PATH_O2_CONFIG, store));

    return station;
}
