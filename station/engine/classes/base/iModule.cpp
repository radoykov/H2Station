#include "iModule.h"

namespace software {

const char *segmentOf(ModuleType t) {
    switch (t) {
        case ModuleType::Stack:    return "stack";
        case ModuleType::Water:    return "water";
        case ModuleType::Cooler:   return "cooler";
        case ModuleType::Hydrogen: return "hydrogen";
        case ModuleType::Oxygen:   return "oxygen";
    }
    return "";
}

bool typeFromSegment(const std::string &s, ModuleType &out) {
    if (s == "stack")    { out = ModuleType::Stack;    return true; }
    if (s == "water")    { out = ModuleType::Water;    return true; }
    if (s == "cooler")   { out = ModuleType::Cooler;   return true; }
    if (s == "hydrogen") { out = ModuleType::Hydrogen; return true; }
    if (s == "oxygen")   { out = ModuleType::Oxygen;   return true; }
    return false;
}

bool paramFromName(const std::string &s, Param &out) {
    if (s == "current_density") { out = Param::CurrentDensity; return true; }
    if (s == "flow")            { out = Param::Flow;           return true; }
    if (s == "valve")           { out = Param::Valve;          return true; }
    return false;
}

void to_json(nlohmann::json &j, const ModuleDescriptor &d) {
    j = nlohmann::json{
        {"type", d.type},
        {"id", d.id},
        {"name", d.name},
        {"config", d.config},
        {"gauges", d.gauges},
    };
}

} // namespace software
