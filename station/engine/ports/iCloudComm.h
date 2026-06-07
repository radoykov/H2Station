#pragma once
#include <string>

namespace ports {
    /**
     * @brief Cloud communication interface
     */
    class ICloudComm {
    public:
        virtual ~ICloudComm() = default;

        virtual void start() = 0;

        virtual void stop() = 0;

        virtual void publish(const std::string &topic, const std::string &payload, int qos = 1) = 0;
    };
}
