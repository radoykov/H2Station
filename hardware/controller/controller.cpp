#include "controller.h"
#include <algorithm>
#include <thread>

controller::Controller::Controller() : ctx(1), socket(ctx, zmq::socket_type::router), missedId(""), missedCount(0) {
}

controller::Controller::~Controller() {
    socket.close();
    ctx.shutdown();
    ctx.close();
}

void controller::Controller::initConnection(const std::string &port) {
    this->socket.bind("tcp://127.0.0.1:" + port);
    //Wait to bind on some port
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
}

void controller::Controller::handshakes() {
    zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
    zmq::message_t identity, payload;

    // Drain all pending handshakes before doing clock work
    while (zmq::poll(items, 1, std::chrono::milliseconds(100)) > 0
           && (items[0].revents & ZMQ_POLLIN)) {
        if (!socket.recv(identity) || !socket.recv(payload)) continue;

        std::string idStr = identity.to_string();
        interface::controller::HandshakeMsg msg;
        msg.ParseFromArray(payload.data(), payload.size());

        if (msg.type() == interface::controller::HandshakeMsg::Hello) {
            if (idStr.find("water") != std::string::npos) {
                if (std::find(waterTanks.begin(), waterTanks.end(), idStr) == waterTanks.end())
                    waterTanks.emplace_back(idStr);
            } else if (idStr.find("stack") != std::string::npos) {
                if (std::find(stacks.begin(), stacks.end(), idStr) == stacks.end())
                    stacks.emplace_back(idStr);
            } else {
                continue;
            }
            //Send ACK
            interface::controller::HandshakeMsg ack;
            ack.set_type(interface::controller::HandshakeMsg::ACK);
            socket.send(zmq::buffer(idStr), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(ack.SerializeAsString()), zmq::send_flags::none);
        }
    }
}

void controller::Controller::sendClock() {
    // First register any new clients
    handshakes();

    messages.clear(); // Don't accumulate stale messages across ticks

    //Broadcast clock tick
    auto sendClockTo = [this](const std::string &id) {
        static interface::controller::Clock clockMsg;
        socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
        socket.send(zmq::buffer(clockMsg.SerializeAsString()), zmq::send_flags::none);
    };

    for (const auto &id: stacks)
        sendClockTo(id);
    for (const auto &id: waterTanks)
        sendClockTo(id);

    //Collects data for a set of time
    zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
    int received = 0;
    int target = waterTanks.size() + stacks.size();
    if (target == 0) return;

    auto start = std::chrono::steady_clock::now();
    auto timeout = std::chrono::milliseconds(500);
    zmq::message_t identity, payload;

    while (received < target && std::chrono::steady_clock::now() - start < timeout) {
        auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(
            timeout - (std::chrono::steady_clock::now() - start));

        if (zmq::poll(items, 1, remaining) > 0 && (items[0].revents & ZMQ_POLLIN)) {
            if (!socket.recv(identity) || !socket.recv(payload)) continue;

            std::string idStr = identity.to_string();
            interface::controller::DataTypes data;
            if (data.ParseFromArray(payload.data(), payload.size())) {
                messages.emplace_back(idStr, data);
                received++;
            }
            // Ignore anything that isn't valid clock data
        }
    }
    //Check if some dealer is not active
    auto findMissing = [&](const std::vector<std::string> &ids) -> std::string {
        for (const auto &id: ids) {
            auto it = std::find_if(messages.begin(), messages.end(),
                                   [&](const auto &msg) { return msg.first == id; });
            //if it does not exist
            if (it == messages.end())
                return id;
        }
        return {};
    };
    if (messages.size() != (stacks.size() + waterTanks.size())) {
        //Find the distinct id
        if (missedCount == 0) {
            missedId = findMissing(stacks);

            if (missedId.empty())
                missedId = findMissing(waterTanks);
            missedCount++;
            //Delete id
        } else if (missedCount >= MAX_MISSED) {
            if (findMissing(stacks) == missedId) {
                stacks.erase(std::ranges::remove(stacks, missedId).begin(), stacks.end());
            } else {
                waterTanks.erase(std::remove(waterTanks.begin(), waterTanks.end(), missedId), waterTanks.end());
            }
            missedCount = 0;
            missedId = "";
        } else {
            missedCount++;
        }
    } else {
        missedCount = 0;
        missedId = "";
    }

    //Logic
    //Suppliers - stack
    //Consumers - waterTanks
    float sumData = 0.0, sumWork = 0.0;
    for (auto &[id, msg]: messages) {
        //Is in array
        if (std::find(stacks.begin(), stacks.end(), id) != stacks.end()) {
            auto stack = msg.stack();
            sumWork += stack.cellcurrentdensity();
        } else {
            auto water = msg.water();
            sumWork += water.state();
        }
    }

    //Send to other devices calculated data
    for (auto &[id, msg]: messages) {
        //If not in waterTanks
        if (std::find(waterTanks.begin(), waterTanks.end(), id) == waterTanks.end()) continue;
        auto waterMsg = msg.water();
        interface::controller::StackData result;

        result.set_cellcurrentdensity((sumData / sumWork) * waterMsg.state());

        socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
        socket.send(zmq::buffer(result.SerializeAsString()), zmq::send_flags::none);
    }
}

void controller::Controller::destroyConnection() {
    socket.close();
}
