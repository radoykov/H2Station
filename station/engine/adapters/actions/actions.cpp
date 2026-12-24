#include "actions.h"
#include <chrono>

namespace {
    // Modules look for commands every 50 ms
    constexpr std::chrono::milliseconds kAckTimeout{300};
}

adapters::Actions::Actions() : ctx(1), socket(ctx, zmq::socket_type::router), errorACK(false) {
    connectionOrBindTime = 500;
}

adapters::Actions::~Actions() {
    socket.close();
    ctx.shutdown();
    ctx.close();
}

void adapters::Actions::initCommunication(const std::string &port) {
    socket.bind("tcp://127.0.0.1:" + port);
    // Give the hardware processes time to connect before the first send.
    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));
}

void adapters::Actions::sendData(const std::string &mqId, interface::commands::CommandEnvelope cmd) {
    if (!this->socket) return;

    // The hardware side expects the bare module message, not the envelope.
    std::string payload;
    switch (cmd.payload_case()) {
        case interface::commands::CommandEnvelope::kStack: payload = cmd.stack().SerializeAsString();
            break;
        case interface::commands::CommandEnvelope::kWater: payload = cmd.water().SerializeAsString();
            break;
        case interface::commands::CommandEnvelope::kCooler: payload = cmd.cooler().SerializeAsString();
            break;
        case interface::commands::CommandEnvelope::kHydrogen: payload = cmd.hydrogen().SerializeAsString();
            break;
        case interface::commands::CommandEnvelope::kOxygen: payload = cmd.oxygen().SerializeAsString();
            break;
        default: return;
    }

    std::lock_guard<std::mutex> lock(sockMtx);
    socket.send(zmq::buffer(mqId), zmq::send_flags::sndmore);
    socket.send(zmq::buffer(payload), zmq::send_flags::none);

    const auto deadline = std::chrono::steady_clock::now() + kAckTimeout;
    bool acknowledged = false;
    while (!acknowledged) {
        const auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(
            deadline - std::chrono::steady_clock::now());
        zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
        if (remaining.count() <= 0 || zmq::poll(items, 1, remaining) <= 0) break;

        zmq::message_t id, msg;
        (void) socket.recv(id, zmq::recv_flags::none);
        (void) socket.recv(msg, zmq::recv_flags::none);
        // A late ACK of another module must not confirm this command
        acknowledged = id.to_string_view() == mqId;
    }
    errorACK = !acknowledged; // reflect this send; don't latch a transient miss forever
}

bool adapters::Actions::getErrorACKFlag() const {
    return errorACK;
}
