#pragma once
#include <string>
#include <functional>

namespace ports {
    /**
     * @brief Cloud communication port (station <-> cloud).
     *
     * One physical MQTT connection carries two logical flows:
     *   1. Data / telemetry uplink   — station -> cloud  (publish)
     *   2. Command downlink          — cloud -> station  (command handler)
     */
    class ICloudComm {
    public:
        /**
         * @brief Inbound command callback, invoked on the adapter's network
         *        thread. Implementations MUST be cheap and thread-safe
         *        (e.g. enqueue and return). The return value is the ACK result
         *        the adapter publishes back to the cloud:
         *        true  -> command accepted, false -> rejected.
         */
        using CommandHandler = std::function<bool(const std::string &topic, const std::string &payload)>;

        virtual ~ICloudComm() = default;

        // Connect
        virtual void start() = 0;

        // Disconnect
        virtual void stop() = 0;

        /**
         * @brief Flow 1 — publish a data message to the cloud.
         * @param topic     Fully-qualified topic
         * @param payload   Serialized protobuf bytes.
         * @param qos       0 = at-most-once (fast, lossy), 1 = at-least-once.
         * @param retained  Keep on the broker for late subscribers (e.g. the module inventory). Telemetry leaves this false.
         */
        virtual void publish(const std::string &topic, const std::string &payload, int qos = 1,
                             bool retained = false) = 0;

        // Register the downlink command handler
        virtual void setCommandHandler(CommandHandler handler) = 0;

        // True while the broker connection is up
        virtual bool isConnected() const = 0;
    };
}
