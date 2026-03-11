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
                if (!std::ranges::any_of(waterTanks, [&](const ControllerDataWaterTank &d) { return d.id == idStr; }))
                    waterTanks.emplace_back(ControllerDataWaterTank{idStr});
            } else if (idStr.find("stack") != std::string::npos) {
                if (!std::ranges::any_of(stacks, [&](const ControllerDataStack &d) { return d.id == idStr; }))
                    stacks.emplace_back(ControllerDataStack{idStr, msg.cellactivearea()});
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

    for (const auto &[id, _]: stacks)
        sendClockTo(id);
    for (const auto &[id]: waterTanks)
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
            if (std::ranges::any_of(waterTanks, [&](const ControllerDataWaterTank &d) { return d.id == idStr; })) {
                interface::controller::WaterTankData waterMsg;
                if (waterMsg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_water()->CopyFrom(waterMsg);
                    messages.emplace_back(idStr, data);
                    received++;
                }
            } else {
                interface::controller::StackData stackMsg;
                if (stackMsg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_stack()->CopyFrom(stackMsg);
                    messages.emplace_back(idStr, data);
                    received++;
                }
            }
            // Ignore anything that isn't valid clock data
        }
    }
    //Check if some dealer is not active
    auto findMissing = [&]<typename T>(const std::vector<T> &ids) -> std::string {
        for (const auto &item: ids) {
            auto it = std::ranges::find_if(messages,
                                           [&](const auto &msg) { return msg.first == item.id; });
            if (it == messages.end())
                return item.id;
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
                std::erase_if(stacks, [&](const ControllerDataStack &d) { return d.id == missedId; });
            } else {
                std::erase_if(waterTanks, [&](const ControllerDataWaterTank &d) { return d.id == missedId; });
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
    float sumStack = 0.0, sumWater = 0.0, sumArea = 0.0;
    for (auto &[id, msg]: messages) {
        //Is in array
        if (auto it = std::ranges::find_if(stacks, [&](const ControllerDataStack &d) { return d.id == id; });
            it != stacks.end()) {
            auto stack = msg.stack();
            sumStack += stack.cellcurrentdensity();
            sumArea += it->cellActiveArea;
        } else {
            auto water = msg.water();
            sumWater += water.flow();
        }
    }
    //Prevents divition on zero
    sumWater = sumWater > 0 ? sumWater : -0.001f;
    sumStack = sumStack > 0 ? sumStack : 0.001f;

    //Send to other devices calculated data
    for (auto &[id, msg]: messages) {
        interface::controller::DataTypes result;

        if (std::ranges::any_of(waterTanks, [&](const ControllerDataWaterTank &d) { return d.id == id; })) {
            // Use mutable_stack() to get a pointer to the embedded sub-message
            //Calculate ratio
            float myShareWater = (msg.water().flow() / sumWater) * sumStack;
            result.mutable_water()->set_flow(
                calculateFlow(sumArea, myShareWater)
            );
            //Send
            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(result.water().SerializeAsString()), zmq::send_flags::none);
        } else {
            //Calculate ratio
            float myShareStack = (msg.stack().cellcurrentdensity() / sumStack) * sumWater;
            //Extractiong each active area
            if (auto it = std::ranges::find_if(stacks, [&](const ControllerDataStack &d) { return d.id == id; });
                it != stacks.end()) {
                result.mutable_stack()->set_cellcurrentdensity(
                    calculateCurrentDensity(it->cellActiveArea, myShareStack)
                );
                //Send
                socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
                socket.send(zmq::buffer(result.stack().SerializeAsString()), zmq::send_flags::none);
            }
        }
    }
}

void controller::Controller::destroyConnection() {
    socket.close();
}

float controller::Controller::calculateFlow(float cellActiveArea, float cellCurrentDensity) {
    int F = 96485; // C/mol
    float molarVolume = 0.018f; // L/mol (liquid)
    return (cellCurrentDensity * cellActiveArea / (2 * F)) * molarVolume; // Liters/s
}

float controller::Controller::calculateCurrentDensity(float cellActiveArea, float flowLitersPerSec) {
    int F = 96485; // C/mol
    float molarVolume = 0.018f; // L/mol
    return (flowLitersPerSec * 2 * F) / (molarVolume * cellActiveArea);
}
