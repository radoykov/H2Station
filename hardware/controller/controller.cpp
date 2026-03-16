#include "controller.h"
#include <algorithm>
#include <thread>

#include "timer/timer.h"

controller::Controller::Controller(std::unique_ptr<hardwareConfig::LinksStructure> s) : ctx(1),
    socket(ctx, zmq::socket_type::router), links(std::move(s)), missedId(""), missedCount(0) {
    auto timer = timer::Timer();
    this->connectionOrBindTime = timer.data->connectionOrBind;
    this->pollMsgsTime = timer.data->pollMsgs;
}

controller::Controller::~Controller() {
    socket.close();
    ctx.shutdown();
    ctx.close();
}

void controller::Controller::initConnection(const std::string &port) {
    this->socket.bind("tcp://127.0.0.1:" + port);
    //Wait to bind on some port
    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(this->connectionOrBindTime)));
}

void controller::Controller::handshakes() {
    zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
    zmq::message_t identity, payload;

    while (zmq::poll(items, 1, std::chrono::milliseconds(static_cast<int>(pollMsgsTime))) > 0
           && (items[0].revents & ZMQ_POLLIN)) {
        if (!socket.recv(identity) || !socket.recv(payload)) continue;

        std::string idStr = identity.to_string();
        interface::controller::HandshakeMsg msg;
        msg.ParseFromArray(payload.data(), payload.size());

        if (msg.type() == interface::controller::HandshakeMsg::Hello) {
            if (idStr.find("water") != std::string::npos) {
                if (!containsId(waterTanks, idStr))
                    waterTanks.emplace_back(ControllerDataWaterTank{idStr});
            } else if (idStr.find("stack") != std::string::npos) {
                if (!containsId(stacks, idStr))
                    stacks.emplace_back(ControllerDataStack{idStr, msg.cellactivearea()});
            } else if (idStr.find("cooler") != std::string::npos) {
                if (!containsId(coolers, idStr))
                    coolers.emplace_back(ControllerDataCooler{idStr});
            } else {
                continue;
            }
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
    //Broadcast
    for (const auto &[id, _]: stacks)
        sendClockTo(id);
    for (const auto &[id]: waterTanks)
        sendClockTo(id);
    for (const auto &[id]: coolers)
        sendClockTo(id);

    //Receiving data
    recvMessages(waterTanks.size() + stacks.size() + coolers.size());

    //Check for disappear dealers
    checkForRedundancy(waterTanks.size() + stacks.size() + coolers.size());

    //Returns agregated data
    sendMessages();
}

void controller::Controller::recvMessages(int msgsCount) {
    zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
    int received = 0;
    if (msgsCount == 0) return;

    auto start = std::chrono::steady_clock::now();
    auto timeout = std::chrono::milliseconds(static_cast<int>(pollMsgsTime));
    zmq::message_t identity, payload;

    while (received < msgsCount && std::chrono::steady_clock::now() - start < timeout) {
        auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(
            timeout - (std::chrono::steady_clock::now() - start));

        if (zmq::poll(items, 1, remaining) > 0 && (items[0].revents & ZMQ_POLLIN)) {
            if (!socket.recv(identity) || !socket.recv(payload)) continue;

            std::string idStr = identity.to_string();
            interface::controller::DataTypesIn data;

            if (containsId(waterTanks, idStr)) {
                interface::controller::WaterTankDataIn waterMsg;
                if (waterMsg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_water()->CopyFrom(waterMsg);
                    messages.emplace_back(idStr, data);
                    received++;
                }
            } else if (containsId(stacks, idStr)) {
                interface::controller::StackDataIn stackMsg;
                if (stackMsg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_stack()->CopyFrom(stackMsg);
                    messages.emplace_back(idStr, data);
                    received++;
                }
            } else if (containsId(coolers, idStr)) {
                interface::controller::CoolerDataIn coolerMsg;
                if (coolerMsg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_cooler()->CopyFrom(coolerMsg);
                    messages.emplace_back(idStr, data);
                    received++;
                }
            }
        }
    }
}

void controller::Controller::checkForRedundancy(int msgsCount) {
    if (messages.size() != msgsCount) {
        if (missedCount == 0) {
            missedId = findMissing(stacks);
            if (missedId.empty())
                missedId = findMissing(waterTanks);
            if (missedId.empty())
                missedId = findMissing(coolers);
            missedCount++;
        } else if (missedCount >= MAX_MISSED) {
            if (findMissing(stacks) == missedId)
                eraseId(stacks, missedId);
            else if (findMissing(waterTanks) == missedId)
                eraseId(waterTanks, missedId);
            else if (findMissing(coolers) == missedId)
                eraseId(coolers, missedId);
            missedCount = 0;
            missedId = "";
        } else {
            missedCount++;
        }
    } else {
        missedCount = 0;
        missedId = "";
    }
}

void controller::Controller::sendMessages() {
    if (!links) return;

    processModule(links->module1);
    processModule(links->module2);
}

void controller::Controller::processModule(const std::vector<std::string> &module) {
    float sumStackCurrent = 0.0f, sumStackTemp = 0.0f, sumArea = 0.0f;
    float sumWaterFlow = 0.0f;
    float sumCoolerFlow = 0.0f, sumCoolerTemp = 0.0f;

    int nWater = 0, nCooler = 0, nStacks = 0;

    //Collect data
    for (const auto &id: module) {
        auto msgIt = std::ranges::find_if(messages, [&](const auto &p) { return p.first == id; });
        if (msgIt == messages.end()) continue;

        auto &msg = msgIt->second;

        if (auto it = findId(stacks, id); it != stacks.end()) {
            sumStackCurrent += msg.stack().cellcurrentdensity();
            sumStackTemp += msg.stack().temperature();
            sumArea += it->cellActiveArea;
            nStacks++;
        } else if (containsId(waterTanks, id)) {
            sumWaterFlow += msg.water().flow();
            nWater++;
        } else if (containsId(coolers, id)) {
            sumCoolerFlow += msg.cooler().flow();
            sumCoolerTemp += msg.cooler().temperature();
            nCooler++;
        }
    }

    if (sumArea <= 0) return;

    // Calcutions
    float expectedFlow = calculateFlow(sumArea, sumStackCurrent);

    float pressureWaterStack = sumWaterFlow - expectedFlow;

    float pressureStackCooler = sumCoolerFlow - expectedFlow;

    // Send results
    for (const auto &id: module) {
        //Doesn't contain
        if (auto msgIt = std::ranges::find_if(messages, [&](const auto &p) { return p.first == id; });
            msgIt == messages.end())
            continue;

        interface::controller::DataTypesOut result;

        // Stack
        if (auto it = findId(stacks, id); it != stacks.end()) {
            float areaShare = it->cellActiveArea / sumArea;

            result.mutable_stack()->set_pressurewatertube(pressureWaterStack * areaShare);

            result.mutable_stack()->set_pressurecoolertube(pressureStackCooler * areaShare);

            if (nCooler > 0)
                result.mutable_stack()->set_coolanttemperature(sumCoolerTemp / nCooler);

            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(result.stack().SerializeAsString()), zmq::send_flags::none);
        }

        // WaterTank
        else if (containsId(waterTanks, id)) {
            if (nWater > 0)
                result.mutable_water()->set_pressure(pressureWaterStack / nWater);

            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(result.water().SerializeAsString()), zmq::send_flags::none);
        }

        // Cooler
        else if (containsId(coolers, id)) {
            if (nCooler > 0)
                result.mutable_cooler()->set_pressure(pressureStackCooler / nCooler);

            if (nStacks > 0)
                result.mutable_cooler()->set_stacktemperature(sumStackTemp / nStacks);

            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(result.cooler().SerializeAsString()), zmq::send_flags::none);
        }
    }
}

template<typename T>
std::string controller::Controller::findMissing(const std::vector<T> &ids) {
    for (const auto &item: ids) {
        auto it = std::ranges::find_if(messages, [&](const auto &msg) {
            return msg.first == item.id;
        });

        if (it == messages.end())
            return item.id;
    }

    return {};
}

void controller::Controller::destroyConnection() {
    socket.close();
}

void controller::Controller::sendClockTo(const std::string &id) {
    static interface::controller::Clock clockMsg;
    socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
    socket.send(zmq::buffer(clockMsg.SerializeAsString()), zmq::send_flags::none);
}

template<typename T>
bool controller::Controller::containsId(const std::vector<T> &vec, const std::string &id) {
    return std::ranges::any_of(vec, [&](const T &d) { return d.id == id; });
}

template<typename T>
std::vector<T>::iterator controller::Controller::findId(std::vector<T> &vec, const std::string &id) {
    return std::ranges::find_if(vec, [&](const T &d) { return d.id == id; });
}

template<typename T>
void controller::Controller::eraseId(std::vector<T> &vec, const std::string &id) {
    std::erase_if(vec, [&](const T &d) { return d.id == id; });
}

float controller::Controller::calculateFlow(float cellActiveArea, float cellCurrentDensity) {
    constexpr float F = 96485.0f;      // C/mol
    constexpr float molarMass = 0.018f; // kg/mol

    float massFlow = (cellCurrentDensity * cellActiveArea / (2 * F)) * molarMass; // kg/s

    return massFlow * 1000.0f; // mL/s (because 1 kg ≈ 1 L)
}
