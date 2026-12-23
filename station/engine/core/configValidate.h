#pragma once
#include "classes/stack/config/stackConfig.h"
#include "classes/water/config/waterConfig.h"
#include "classes/cooler/config/coolerConfig.h"
#include "classes/h2/config/hydConfig.h"
#include "classes/o2/config/oxyConfig.h"

namespace config {
/**
 * @brief Physical sanity checks on a module's config, run before the module is
 *        built (startup, runtime add, checkpoint restore). Each throws
 *        std::runtime_error naming the module and the failed check.
 */

void validate(const softwareConfig::StackStruct &c);

void validate(const softwareConfig::WaterStruct &c);

void validate(const softwareConfig::CoolerStruct &c);

void validate(const softwareConfig::H2Struct &c);

void validate(const softwareConfig::O2Struct &c);

} // namespace config
