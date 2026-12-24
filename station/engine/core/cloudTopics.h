#pragma once
#include <string>

/**
 * @brief Canonical MQTT topic scheme for the station <-> cloud link.
 *   stations/{id}/telemetry/{moduleType}/{moduleId}   data uplink  (TelemetryEnvelope)
 *   stations/{id}/commands/{moduleType}/{moduleId}    command down (CommandEnvelope)
 *   stations/{id}/ack/{moduleId}                      command ACK
 *   stations/{id}/status                              online/offline (retained, LWT)
 *   stations/{id}/inventory                           module list + limits (retained, JSON)
 *   stations/{id}/admin                               add/remove/set module  (JSON)
 */
namespace core::cloud {
    std::string base(const std::string &stationId);

    std::string telemetryTopic(const std::string &stationId, const std::string &moduleType,
                               const std::string &moduleId);

    /** Wildcard the adapter subscribes to for all inbound commands. */
    std::string commandFilter(const std::string &stationId);

    std::string ackTopic(const std::string &stationId, const std::string &moduleId);

    std::string statusTopic(const std::string &stationId);

    /** @brief Retained module inventory the station publishes (limits + gauges). */
    std::string inventoryTopic(const std::string &stationId);

    /** @brief Management channel: add/remove a module, set a parameter. */
    std::string adminTopic(const std::string &stationId);

    /**
     * @brief Extract the trailing {moduleId} from a command topic.
     *        "stations/s1/commands/stack/STK-01" -> "STK-01". Empty on miss.
     */
    std::string moduleIdFromTopic(const std::string &topic);
}
