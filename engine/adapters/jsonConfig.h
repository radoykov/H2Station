#pragma once
#include <fstream>
#include <stdexcept>
#include "ports/iConfig.h"
#include "nlohmann/json.hpp"

namespace adapters
{
    /**
     * @brief Config adapter — parses station.json into ports::StationConfig.
     */
    class JsonConfig : public ports::IConfig
    {
    private:
        const char* path;

    public:
        explicit JsonConfig(const char* configPath) : path(configPath) {}

        ports::StationConfig load() const override
        {
            std::ifstream file(path);
            if (!file.is_open())
                throw std::runtime_error(std::string("Cannot open config: ") + path);

            nlohmann::json j;
            file >> j;

            ports::StationConfig cfg;

            for (auto& entry : j.at("stacks"))
                cfg.stacks.push_back(entry.get<softwareConfig::StackStruct>());

            for (auto& entry : j.at("waterTanks"))
                cfg.waterTanks.push_back(entry.get<softwareConfig::WaterStruct>());

            for (auto& entry : j.at("coolers"))
                cfg.coolers.push_back(entry.get<softwareConfig::CoolerStruct>());

            for (auto& entry : j.at("h2Tanks"))
                cfg.h2Tanks.push_back(entry.get<softwareConfig::H2Struct>());

            for (auto& entry : j.at("o2Tanks"))
                cfg.o2Tanks.push_back(entry.get<softwareConfig::O2Struct>());

            return cfg;
        }
    };
}
