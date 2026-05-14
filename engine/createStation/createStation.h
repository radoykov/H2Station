#pragma once
#include <memory>
#include <vector>
#include <string>
#include "../classes/station/station.h"
#include "../store/metrics_store.h"

/**
 * @brief Factory — builds a fully wired Station from station.json.
 * @param store  Shared store — injected into every device class.
 *               The store already owns both communications internally.
 * @return Fully populated Station ready for EngineCore.
 */
std::unique_ptr<software::Station> createStation(const std::shared_ptr<store::Store> &store);

/**
 * @brief Internal helper — reads config, instantiates one device vector.
 *
 * @tparam T softwareConfig struct
 * @tparam U software class
 * @param jsonKey  Key in station.json
 * @param path     Path to station.json
 * @param store    Injected store
 */
template<typename T, typename U>
std::vector<std::unique_ptr<U> > buildDevices(const std::string &jsonKey, const char *path,
                                              std::shared_ptr<store::Store> store);
