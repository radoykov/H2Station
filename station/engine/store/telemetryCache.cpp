#include "telemetryCache.h"
#include "telemetry.pb.h"
#include "zmq.hpp"
#include <thread>
#include <chrono>

namespace {
    // Modules publish every 50 ms, so this much silence means the process is gone
    constexpr std::chrono::seconds kSilenceLimit{2};
}

store::TelemetryCache::TelemetryCache(std::unique_ptr<ports::IHardwareMetrics> metrics)
    : metricsComn(std::move(metrics)) {
}

void store::TelemetryCache::push(const std::string &moduleId, const std::string &field, float value) {
    fieldsF[moduleId + "::" + field].push(value);
}

void store::TelemetryCache::push(const std::string &moduleId, const std::string &field, double value) {
    fieldsD[moduleId + "::" + field].push(value);
}

float store::TelemetryCache::get(const std::string &moduleId, const std::string &field, float) const {
    std::shared_lock lock(dataMtx);
    auto it = fieldsF.find(moduleId + "::" + field);
    return it == fieldsF.end() ? 0.0f : it->second.get();
}

double store::TelemetryCache::get(const std::string &moduleId, const std::string &field, double) const {
    std::shared_lock lock(dataMtx);
    auto it = fieldsD.find(moduleId + "::" + field);
    return it == fieldsD.end() ? 0.0 : it->second.get();
}

void store::TelemetryCache::ingest(const std::string &moduleId, const interface::telemetry::TelemetryEnvelope &env) {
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

void store::TelemetryCache::run() {
    running = true;
    while (running) {
        try {
            auto [moduleId, env] = metricsComn->get();
            if (moduleId.empty()) {
                // Nothing queued: get() is non-blocking, so yield instead of
                // spinning the SUB socket (and taking the data lock) at 100% CPU.
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
                continue;
            }
            std::unique_lock lock(dataMtx);
            ingest(moduleId, env);
            lastSeen[moduleId] = std::chrono::steady_clock::now();
        } catch (const zmq::error_t &e) {
            if (e.num() == ETERM) break; // context destroyed — clean shutdown
            throw;
        }
    }
}

void store::TelemetryCache::stop() {
    running = false;
}

store::ModuleLink store::TelemetryCache::getLink(const std::string &moduleId) const {
    std::shared_lock lock(dataMtx);
    const auto it = lastSeen.find(moduleId);
    if (it == lastSeen.end()) return ModuleLink::NeverSeen;
    const auto silence = std::chrono::steady_clock::now() - it->second;
    return silence <= kSilenceLimit ? ModuleLink::Online : ModuleLink::Lost;
}

softwareConfig::CoolerData store::TelemetryCache::getCooler(const std::string &moduleId) const {
    return {
        get(moduleId, "temperature", float{}),
        get(moduleId, "flow", float{}),
    };
}

softwareConfig::FuelData store::TelemetryCache::getFuelTank(const std::string &moduleId) const {
    return {
        get(moduleId, "level", float{}),
        get(moduleId, "temperature", float{}),
        get(moduleId, "flow", float{}),
        get(moduleId, "pressure", float{}),
    };
}

softwareConfig::StackData store::TelemetryCache::getStack(const std::string &moduleId) const {
    return {
        get(moduleId, "temperature", float{}),
        get(moduleId, "currentDensity", float{}),
        get(moduleId, "current", float{}),
        get(moduleId, "voltage", float{}),
    };
}

softwareConfig::HydrogenData store::TelemetryCache::getHydrogen(const std::string &moduleId) const {
    return {
        get(moduleId, "outerPressure", double{}),
        get(moduleId, "innerPressure", double{}),
        get(moduleId, "temperature", float{}),
        get(moduleId, "valvePos", float{}),
    };
}

softwareConfig::OxygenData store::TelemetryCache::getOxygen(const std::string &moduleId) const {
    return {
        get(moduleId, "outerPressure", double{}),
        get(moduleId, "innerPressure", double{}),
        get(moduleId, "temperature", float{}),
        get(moduleId, "valvePos", float{}),
    };
}
