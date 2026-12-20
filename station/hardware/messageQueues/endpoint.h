#pragma once
#include <cstdlib>
#include <string>

namespace messageQueues {
    /**
     * @brief Builds the TCP endpoint of the controller/engine for the given port.
     *
     * The host defaults to localhost and can be overridden with H2_ZMQ_BIND_ADDR
     * (used when the station runs inside containers).
     */
    inline std::string tcpEndpoint(const std::string &port) {
        const char *host = std::getenv("H2_ZMQ_BIND_ADDR");
        return "tcp://" + std::string(host ? host : "127.0.0.1") + ":" + port;
    }
}
