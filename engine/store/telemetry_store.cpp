#include "telemetry_store.h"

void store::TelemetryStore::push(const std::string& moduleId, const std::string& field, float value)
{
    std::lock_guard lock(mtx);
    fields[moduleId + "::" + field].push(value);
}

float store::TelemetryStore::get(const std::string& moduleId, const std::string& field)
{
    std::lock_guard lock(mtx);
    auto it = fields.find(moduleId + "::" + field);
    if (it == fields.end()) return 0.0f;
    return it->second.get();
}