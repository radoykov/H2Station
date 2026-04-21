#pragma once
#include <mutex>
#include <string>
#include <unordered_map>
#include "filter.h"

namespace store
{
    class TelemetryStore
    {
    private:
        std::mutex mtx;
        std::unordered_map<std::string, RollingAvg<float, 5>> fields;

    public:
        TelemetryStore() = default;
        ~TelemetryStore() = default;

        void push(const std::string& moduleId, const std::string& field, float value);
        float get(const std::string& moduleId, const std::string& field);
    };
}