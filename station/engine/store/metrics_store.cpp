#include "metrics_store.h"
#include "telemetry.pb.h"
#include "commands.pb.h"
#include "zmq.hpp"

store::Store::Store(std::unique_ptr<ports::IMetrics> metrics, std::unique_ptr<ports::IAction> actions)
    : metricsComn(std::move(metrics)), actionsComn(std::move(actions)) {
}

void store::Store::push(const std::string &moduleId, const std::string &field, float value) {
    fieldsF[moduleId + "::" + field].push(value);
}

void store::Store::push(const std::string &moduleId, const std::string &field, double value) {
    fieldsD[moduleId + "::" + field].push(value);
}

float store::Store::get(const std::string &moduleId, const std::string &field, float) const {
    std::shared_lock lock(dataMtx);
    auto it = fieldsF.find(moduleId + "::" + field);
    return it == fieldsF.end() ? 0.0f : it->second.get();
}

double store::Store::get(const std::string &moduleId, const std::string &field, double) const {
    std::shared_lock lock(dataMtx);
    auto it = fieldsD.find(moduleId + "::" + field);
    return it == fieldsD.end() ? 0.0 : it->second.get();
}

// Ingest

void store::Store::ingest(const std::string &moduleId, const interface::telemetry::TelemetryEnvelope &env) {
    using E = interface::telemetry::TelemetryEnvelope;

    switch (env.payload_case()) {
        case E::kFuel: {
            const auto &f = env.fuel();
            push(moduleId, "level", f.level());
            push(moduleId, "temperature", f.temperature());
            push(moduleId, "flow", f.flow());
            push(moduleId, "pressure", f.pressure());
            break;
        }
        case E::kStack: {
            const auto &s = env.stack();
            push(moduleId, "temperature", s.temperature());
            push(moduleId, "currentDensity", s.currentdensity());
            push(moduleId, "current", s.current());
            push(moduleId, "voltage", s.voltage());
            break;
        }
        case E::kCooler: {
            const auto &c = env.cooler();
            push(moduleId, "temperature", c.temperature());
            push(moduleId, "flow", c.flow());
            break;
        }
        case E::kHydrogen: {
            const auto &h = env.hydrogen();
            push(moduleId, "outerPressure", h.outerpressure());
            push(moduleId, "innerPressure", h.innnerpressure());
            push(moduleId, "temperature", static_cast<float>(h.temperature()));
            push(moduleId, "valvePos", h.valvepos());
            break;
        }
        case E::kOxygen: {
            const auto &o = env.oxygen();
            push(moduleId, "outerPressure", o.outerpressure());
            push(moduleId, "innerPressure", o.innnerpressure());
            push(moduleId, "temperature", static_cast<float>(o.temperature()));
            push(moduleId, "valvePos", o.valvepos());
            break;
        }
        default:
            break;
    }
}

void store::Store::run() {
    running = true;
    while (running) {
        try {
            auto [moduleId, env] = metricsComn->get();
            std::unique_lock lock(dataMtx);
            ingest(moduleId, env);
        } catch (const zmq::error_t &e) {
            if (e.num() == ETERM) break; // context destroyed — clean shutdown
            throw;
        }
    }
}

void store::Store::stop() {
    running = false;
}

softwareConfig::CoolerData store::Store::getCooler(const std::string &moduleId) const {
    return {
        get(moduleId, "temperature", float{}),
        get(moduleId, "flow", float{}),
    };
}

softwareConfig::FuelData store::Store::getFuelTank(const std::string &moduleId) const {
    return {
        get(moduleId, "level", float{}),
        get(moduleId, "temperature", float{}),
        get(moduleId, "flow", float{}),
        get(moduleId, "pressure", float{}),
    };
}

softwareConfig::StackData store::Store::getStack(const std::string &moduleId) const {
    return {
        get(moduleId, "temperature", float{}),
        get(moduleId, "currentDensity", float{}),
        get(moduleId, "current", float{}),
        get(moduleId, "voltage", float{}),
    };
}

softwareConfig::HydrogenData store::Store::getHydrogen(const std::string &moduleId) const {
    return {
        get(moduleId, "outerPressure", double{}),
        get(moduleId, "innerPressure", double{}),
        get(moduleId, "temperature", float{}),
        get(moduleId, "valvePos", float{}),
    };
}

softwareConfig::OxygenData store::Store::getOxygen(const std::string &moduleId) const {
    return {
        get(moduleId, "outerPressure", double{}),
        get(moduleId, "innerPressure", double{}),
        get(moduleId, "temperature", float{}),
        get(moduleId, "valvePos", float{}),
    };
}

void store::Store::setCoolerFlow(const std::string &moduleId, float flow) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *c = env.mutable_cooler();
    c->set_command(interface::commands::Cooler::SetFluidFlow);
    c->set_value(flow);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::Store::setWaterTankFlow(const std::string &moduleId, float flow) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *w = env.mutable_water();
    w->set_command(interface::commands::WaterTank::SetWaterFlow);
    w->set_value(flow);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::Store::setStackCurrentDensity(const std::string &moduleId, float density) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *s = env.mutable_stack();
    s->set_command(interface::commands::Stack::SetCurrentDensity);
    s->set_value(density);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::Store::setHydrogenValve(const std::string &moduleId, int pos) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *h = env.mutable_hydrogen();
    h->set_command(interface::commands::Hydrogen::SetValve);
    h->set_value(pos);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::Store::startHydrogenRefuel(const std::string &moduleId) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    env.mutable_hydrogen()->set_command(interface::commands::Hydrogen::StartRefueling);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::Store::stopHydrogenRefuel(const std::string &moduleId) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    env.mutable_hydrogen()->set_command(interface::commands::Hydrogen::StopRefueling);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::Store::setOxygenValve(const std::string &moduleId, int pos) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    auto *o = env.mutable_oxygen();
    o->set_command(interface::commands::Oxygen::SetValve);
    o->set_value(pos);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::Store::startOxygenRefuel(const std::string &moduleId) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    env.mutable_oxygen()->set_command(interface::commands::Oxygen::StartRefueling);
    actionsComn->sendData(moduleId, std::move(env));
}

void store::Store::stopOxygenRefuel(const std::string &moduleId) {
    std::lock_guard lock(commandMtx);
    interface::commands::CommandEnvelope env;
    env.mutable_oxygen()->set_command(interface::commands::Oxygen::StopRefueling);
    actionsComn->sendData(moduleId, std::move(env));
}
