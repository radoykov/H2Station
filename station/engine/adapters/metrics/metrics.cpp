#include "metrics.h"
#include <thread>
#include <memory>

adapters::Metrics::Metrics()
    : ctx(1), socket(ctx, zmq::socket_type::sub) {
    connectionOrBindTime = 500;
}

adapters::Metrics::~Metrics() { stop(); }

void adapters::Metrics::initCommunication(const std::string &port) {
    socket.set(zmq::sockopt::subscribe, "");
    socket.bind("tcp://127.0.0.1:" + port);
    // Give the hardware processes time to connect before the first read.
    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));
}

void adapters::Metrics::stop() {
    socket.close();
}

std::pair<std::string, interface::telemetry::TelemetryEnvelope> adapters::Metrics::get() {
    interface::telemetry::TelemetryEnvelope envelope{};

    zmq::message_t id, payload;
    if (!socket.recv(id, zmq::recv_flags::dontwait)) return {"", envelope};
    if (!id.more()) return {"", envelope};
    if (!socket.recv(payload, zmq::recv_flags::none)) return {"", envelope};

    const std::string topic(static_cast<char *>(id.data()), id.size());

    // Topic is the module's mqId, e.g. "water_hw_01_1" — route by prefix.
    if (topic.starts_with("stack")) {
        envelope.mutable_stack()->ParseFromArray(payload.data(), payload.size());
    } else if (topic.starts_with("water")) {
        envelope.mutable_fuel()->ParseFromArray(payload.data(), payload.size());
    } else if (topic.starts_with("cooler")) {
        envelope.mutable_cooler()->ParseFromArray(payload.data(), payload.size());
    } else if (topic.starts_with("h2")) {
        envelope.mutable_hydrogen()->ParseFromArray(payload.data(), payload.size());
    } else if (topic.starts_with("o2")) {
        envelope.mutable_oxygen()->ParseFromArray(payload.data(), payload.size());
    }

    return {topic, envelope};
}
