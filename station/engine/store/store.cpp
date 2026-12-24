#include "store.h"

store::Store::Store(std::unique_ptr<ports::IHardwareMetrics> metrics, std::unique_ptr<ports::IHardwareActions> actions)
    : telemetry(std::move(metrics)), commands(std::move(actions)) {
}

void store::Store::run() {
    telemetry.run();
}

void store::Store::stop() {
    telemetry.stop();
}

store::ModuleLink store::Store::getLink(const std::string &moduleId) const {
    return telemetry.getLink(moduleId);
}

softwareConfig::CoolerData store::Store::getCooler(const std::string &moduleId) const {
    return telemetry.getCooler(moduleId);
}

softwareConfig::FuelData store::Store::getFuelTank(const std::string &moduleId) const {
    return telemetry.getFuelTank(moduleId);
}

softwareConfig::StackData store::Store::getStack(const std::string &moduleId) const {
    return telemetry.getStack(moduleId);
}

softwareConfig::HydrogenData store::Store::getHydrogen(const std::string &moduleId) const {
    return telemetry.getHydrogen(moduleId);
}

softwareConfig::OxygenData store::Store::getOxygen(const std::string &moduleId) const {
    return telemetry.getOxygen(moduleId);
}

void store::Store::setCoolerFlow(const std::string &moduleId, float flow) {
    commands.setCoolerFlow(moduleId, flow);
}

void store::Store::setWaterTankFlow(const std::string &moduleId, float flow) {
    commands.setWaterTankFlow(moduleId, flow);
}

void store::Store::setStackCurrentDensity(const std::string &moduleId, float density) {
    commands.setStackCurrentDensity(moduleId, density);
}

void store::Store::setHydrogenValve(const std::string &moduleId, float pos) {
    commands.setHydrogenValve(moduleId, pos);
}

void store::Store::setOxygenValve(const std::string &moduleId, float pos) {
    commands.setOxygenValve(moduleId, pos);
}

void store::Store::startHydrogenRefuel(const std::string &moduleId, float flow) {
    commands.startHydrogenRefuel(moduleId, flow);
}

void store::Store::stopHydrogenRefuel(const std::string &moduleId) {
    commands.stopHydrogenRefuel(moduleId);
}

void store::Store::startOxygenRefuel(const std::string &moduleId, float flow) {
    commands.startOxygenRefuel(moduleId, flow);
}

void store::Store::stopOxygenRefuel(const std::string &moduleId) {
    commands.stopOxygenRefuel(moduleId);
}
