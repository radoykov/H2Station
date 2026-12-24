#include "cloudTopics.h"

namespace core::cloud {

std::string base(const std::string &stationId) {
    return "stations/" + stationId;
}

std::string telemetryTopic(const std::string &stationId, const std::string &moduleType,
                           const std::string &moduleId) {
    return base(stationId) + "/telemetry/" + moduleType + "/" + moduleId;
}

std::string commandFilter(const std::string &stationId) {
    return base(stationId) + "/commands/+/+";
}

std::string ackTopic(const std::string &stationId, const std::string &moduleId) {
    return base(stationId) + "/ack/" + moduleId;
}

std::string statusTopic(const std::string &stationId) {
    return base(stationId) + "/status";
}

std::string inventoryTopic(const std::string &stationId) {
    return base(stationId) + "/inventory";
}

std::string adminTopic(const std::string &stationId) {
    return base(stationId) + "/admin";
}

std::string moduleIdFromTopic(const std::string &topic) {
    const auto pos = topic.find_last_of('/');
    if (pos == std::string::npos || pos + 1 >= topic.size()) return {};
    return topic.substr(pos + 1);
}

} // namespace core::cloud
