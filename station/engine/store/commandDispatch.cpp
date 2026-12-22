#include "commandDispatch.h"
#include "commands.pb.h"

store::CommandDispatch::CommandDispatch(std::unique_ptr<ports::IAction> actions)
    : actionsComn(std::move(actions)) {
}

void store::CommandDispatch::setCoolerFlow(const std::string &moduleId, float flow) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *c = env.mutable_cooler();
    c->set_command(interface::commands::Cooler::SetFluidFlow);
    c->set_value(flow);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::CommandDispatch::setWaterTankFlow(const std::string &moduleId, float flow) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *w = env.mutable_water();
    w->set_command(interface::commands::WaterTank::SetWaterFlow);
    w->set_value(flow);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::CommandDispatch::setStackCurrentDensity(const std::string &moduleId, float density) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *s = env.mutable_stack();
    s->set_command(interface::commands::Stack::SetCurrentDensity);
    s->set_value(density);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::CommandDispatch::setHydrogenValve(const std::string &moduleId, float pos) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *h = env.mutable_hydrogen();
    h->set_command(interface::commands::Hydrogen::SetValve);
    h->set_value(pos);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::CommandDispatch::startHydrogenRefuel(const std::string &moduleId) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    env.mutable_hydrogen()->set_command(interface::commands::Hydrogen::StartRefueling);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::CommandDispatch::stopHydrogenRefuel(const std::string &moduleId) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    env.mutable_hydrogen()->set_command(interface::commands::Hydrogen::StopRefueling);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::CommandDispatch::setOxygenValve(const std::string &moduleId, float pos) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *o = env.mutable_oxygen();
    o->set_command(interface::commands::Oxygen::SetValve);
    o->set_value(pos);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::CommandDispatch::startOxygenRefuel(const std::string &moduleId) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    env.mutable_oxygen()->set_command(interface::commands::Oxygen::StartRefueling);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::CommandDispatch::stopOxygenRefuel(const std::string &moduleId) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    env.mutable_oxygen()->set_command(interface::commands::Oxygen::StopRefueling);
    actionsComn->sendData(moduleId, std::move(env));
}
