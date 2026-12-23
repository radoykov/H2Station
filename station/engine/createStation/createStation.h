#pragma once
#include <memory>
#include "classes/station/station.h"
#include "store/store.h"

/**
 * @brief Builds the station from the per-type config folders (PATH_*_CONFIG),
 *        one module per JSON file. Every config is validated before use.
 * @param store Shared store handed to every module.
 */
std::unique_ptr<software::Station> createStation(const std::shared_ptr<store::Store> &store);
