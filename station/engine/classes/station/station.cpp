#include "station.h"
#include "core/configValidate.h"
#include <algorithm>
#include <stdexcept>

namespace {
    // Drop the first module with this id from a typed vector. Returns true if
    // one was erased.
    template<typename Mod>
    bool eraseById(std::vector<std::unique_ptr<Mod> > &v, const std::string &id) {
        const auto it = std::find_if(v.begin(), v.end(),
                                     [&](const auto &m) { return m->getId() == id; });
        if (it == v.end()) return false;
        v.erase(it);
        return true;
    }
}

software::Station::Station() = default;

void software::Station::setStore(std::shared_ptr<store::Store> s) { store = std::move(s); }

std::shared_lock<std::shared_mutex> software::Station::readScope() const {
    return std::shared_lock<std::shared_mutex>(mtx);
}

void software::Station::reindex() {
    index.clear();
    auto add = [&](auto &vec) {
        for (const auto &m: vec)
            if (!index.emplace(m->getId(), m.get()).second)
                throw std::runtime_error("two modules share the id " + m->getId());
    };
    add(stacks);
    add(tanks);
    add(h2Tanks);
    add(o2Tanks);
    add(coolers);
}

void software::Station::setStacks(std::vector<std::unique_ptr<Stack> > v) {
    std::unique_lock lock(mtx);
    stacks = std::move(v);
    reindex();
}

void software::Station::setTanks(std::vector<std::unique_ptr<Water> > v) {
    std::unique_lock lock(mtx);
    tanks = std::move(v);
    reindex();
}

void software::Station::setH2Tanks(std::vector<std::unique_ptr<H2> > v) {
    std::unique_lock lock(mtx);
    h2Tanks = std::move(v);
    reindex();
}

void software::Station::setO2Tanks(std::vector<std::unique_ptr<O2> > v) {
    std::unique_lock lock(mtx);
    o2Tanks = std::move(v);
    reindex();
}

void software::Station::setCoolers(std::vector<std::unique_ptr<Cooler> > v) {
    std::unique_lock lock(mtx);
    coolers = std::move(v);
    reindex();
}

std::vector<std::unique_ptr<software::Stack> > &software::Station::getStacks() { return stacks; }
std::vector<std::unique_ptr<software::Water> > &software::Station::getWaterTanks() { return tanks; }
std::vector<std::unique_ptr<software::H2> > &software::Station::getH2Tanks() { return h2Tanks; }
std::vector<std::unique_ptr<software::O2> > &software::Station::getO2Tanks() { return o2Tanks; }
std::vector<std::unique_ptr<software::Cooler> > &software::Station::getCoolers() { return coolers; }

// Build the module, register it in its vector and the index. The id comes from
// the config's mqId; reject a clash before taking ownership.
template<typename Struct, typename Mod>
bool software::Station::addTyped(std::vector<std::unique_ptr<Mod> > &vec, const nlohmann::json &cfg) {
    auto props = std::make_unique<Struct>(cfg.get<Struct>());
    // Same physical checks as at startup: limits from the cloud or a checkpoint
    // become live safety limits, so they get no less scrutiny than local files.
    config::validate(*props);
    auto mod = std::make_unique<Mod>(std::move(props), store);
    const std::string id = mod->getId();
    if (index.count(id)) return false;
    index[id] = mod.get();
    vec.push_back(std::move(mod));
    return true;
}

bool software::Station::addFromConfig(ModuleType type, const nlohmann::json &cfg) {
    if (!store) return false;

    std::unique_lock lock(mtx);
    try {
        switch (type) {
            case ModuleType::Stack:    return addTyped<softwareConfig::StackStruct>(stacks, cfg);
            case ModuleType::Water:    return addTyped<softwareConfig::WaterStruct>(tanks, cfg);
            case ModuleType::Cooler:   return addTyped<softwareConfig::CoolerStruct>(coolers, cfg);
            case ModuleType::Hydrogen: return addTyped<softwareConfig::H2Struct>(h2Tanks, cfg);
            case ModuleType::Oxygen:   return addTyped<softwareConfig::O2Struct>(o2Tanks, cfg);
        }
    } catch (const nlohmann::json::exception &) {
        return false; // malformed config
    } catch (const std::runtime_error &) {
        return false; // physically invalid limits; config::validate logged which one
    }
    return false;
}

bool software::Station::removeModule(const std::string &id) {
    std::unique_lock lock(mtx);
    const auto it = index.find(id);
    if (it == index.end()) return false;

    // Park the actuator before the object goes away, then drop it from both the
    // index and the typed vector it lives in.
    it->second->safeStop();
    const ModuleType t = it->second->type();
    index.erase(it);

    switch (t) {
        case ModuleType::Stack:    return eraseById(stacks, id);
        case ModuleType::Water:    return eraseById(tanks, id);
        case ModuleType::Cooler:   return eraseById(coolers, id);
        case ModuleType::Hydrogen: return eraseById(h2Tanks, id);
        case ModuleType::Oxygen:   return eraseById(o2Tanks, id);
    }
    return false;
}

bool software::Station::setParameterById(const std::string &id, Param p, double value) {
    std::shared_lock lock(mtx);
    const auto it = index.find(id);
    if (it == index.end()) return false;
    return it->second->setParameter(p, value);
}

std::vector<software::ModuleDescriptor> software::Station::describe() const {
    std::shared_lock lock(mtx);
    std::vector<ModuleDescriptor> out;
    out.reserve(index.size());
    for (const auto &[id, mod]: index) {
        out.push_back(mod->describe());
        out.back().gauges["online"] = mod->isOnline() ? 1.0 : 0.0;
    }
    return out;
}

bool software::Station::isSafe() const {
    // A silent module can't be judged by its last readings. One that never
    // reported has nothing to judge yet, so its zeros must not count either.
    for (const auto &[id, mod]: index)
        if (mod->isLost()) return false;
    for (const auto &s: stacks)
        if (s->isOnline() && (!s->isTemperatureSafe() || !s->isCurrentDensitySafe() || !s->isVoltageSafe()))
            return false;
    for (const auto &w: tanks)
        if (w->isOnline() && (!w->isLevelSafe() || !w->isTemperatureSafe() || !w->isPressureSafe()))
            return false;
    for (const auto &c: coolers)
        if (c->isOnline() && (!c->isTemperatureSafe()))
            return false;
    for (const auto &h: h2Tanks)
        if (h->isOnline() && (!h->isOuterPressureSafe() || !h->isInnerPressureSafe() || !h->isTemperatureSafe()))
            return false;
    for (const auto &o: o2Tanks)
        if (o->isOnline() && (!o->isOuterPressureSafe() || !o->isInnerPressureSafe() || !o->isTemperatureSafe()))
            return false;
    return true;
}

float software::Station::totalPowerKw() const {
    float sum = 0.0f;
    for (const auto &s: stacks) if (s->isOnline()) sum += s->getPowerKw();
    return sum;
}

float software::Station::totalHydrogenRateKgPerHour() const {
    float sum = 0.0f;
    for (const auto &s: stacks) if (s->isOnline()) sum += s->getHydrogenRateKgPerHour();
    return sum;
}

float software::Station::averageH2Fill() const {
    float sum = 0.0f;
    int reporting = 0;
    for (const auto &t: h2Tanks) {
        if (!t->isOnline()) continue;
        sum += t->getFillFraction();
        ++reporting;
    }
    return reporting > 0 ? sum / static_cast<float>(reporting) : 0.0f;
}

float software::Station::maxStackTemperature() const {
    float max = 0.0f;
    for (const auto &s: stacks) if (s->isOnline()) max = std::max(max, s->getTemperature());
    return max;
}
