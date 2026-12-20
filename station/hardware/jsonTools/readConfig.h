#pragma once
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include "nlohmann/json.hpp"

namespace jsonTools {
    /**
     * @brief Loads a JSON configuration file into a typed structure.
     * @tparam T Configuration structure with an nlohmann from_json mapping
     * @param path Path to the JSON file
     * @throws std::runtime_error when the file is missing or malformed
     */
    template<typename T>
    std::unique_ptr<T> readConfig(const std::string &path) {
        std::ifstream file(path);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open configuration file: " + path);
        }

        nlohmann::json json;
        try {
            file >> json;
        } catch (const nlohmann::json::exception &e) {
            throw std::runtime_error("Invalid JSON in " + path + ": " + e.what());
        }

        return std::make_unique<T>(json.get<T>());
    }
}
