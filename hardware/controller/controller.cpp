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
            if (idStr.find("stack") != std::string::npos) {
                if (!containsId(stacks, idStr))
                    stacks.emplace_back(ControllerDataStack{idStr, msg.cellactivearea()});
            }
            //Water
            else if (idStr.find("water") != std::string::npos) {
                if (!containsId(waterTanks, idStr))
                    waterTanks.emplace_back(ControllerDataOtherModules{idStr});
                //Cooler
            } else if (idStr.find("cooler") != std::string::npos) {
                if (!containsId(coolers, idStr))
                    coolers.emplace_back(ControllerDataOtherModules{idStr});
                //Oxygen
            } else if (idStr.find("o2") != std::string::npos) {
                if (!containsId(o2Tanks, idStr))
                    o2Tanks.emplace_back(ControllerDataOtherModules{idStr});
                //Hydrogen
            } else if (idStr.find("h2") != std::string::npos) {
                if (!containsId(h2Tanks, idStr))
                    h2Tanks.emplace_back(ControllerDataOtherModules{idStr});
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
    for (const auto &[id]: o2Tanks)
        sendClockTo(id);
    for (const auto &[id]: h2Tanks)
        sendClockTo(id);

    int totalSize = waterTanks.size() + stacks.size() + coolers.size() + o2Tanks.size() + h2Tanks.size();
    //Receiving data
    recvMessages(totalSize);

    //Check for disappear dealers
    checkForRedundancy(totalSize);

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
            //Stacks
            if (containsId(stacks, idStr)) {
                interface::controller::StackDataIn stackMsg;
                if (stackMsg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_stack()->CopyFrom(stackMsg);
                    messages.emplace_back(idStr, data);
                    received++;
                }
                //Water
            } else if (containsId(waterTanks, idStr)) {
                interface::controller::WaterTankDataIn waterMsg;
                if (waterMsg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_water()->CopyFrom(waterMsg);
                    messages.emplace_back(idStr, data);
                    received++;
                }
                //Cooler
            } else if (containsId(coolers, idStr)) {
                interface::controller::CoolerDataIn coolerMsg;
                if (coolerMsg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_cooler()->CopyFrom(coolerMsg);
                    messages.emplace_back(idStr, data);
                    received++;
                }
                //Oxygen
            } else if (containsId(o2Tanks, idStr)) {
                interface::controller::OxygenDataIn o2Msg;
                if (o2Msg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_oxygen()->CopyFrom(o2Msg);
                    messages.emplace_back(idStr, data);
                    received++;
                }
                //Hydrogen
            } else if (containsId(h2Tanks, idStr)) {
                interface::controller::HydrogenDataIn h2Msg;
                if (h2Msg.ParseFromArray(payload.data(), payload.size())) {
                    data.mutable_hydrogen()->CopyFrom(h2Msg);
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
            if (missedId.empty())
                missedId = findMissing(o2Tanks);
            if (missedId.empty())
                missedId = findMissing(h2Tanks);
            missedCount++;
        } else if (missedCount >= MAX_MISSED) {
            if (findMissing(stacks) == missedId)
                eraseId(stacks, missedId);
            else if (findMissing(waterTanks) == missedId)
                eraseId(waterTanks, missedId);
            else if (findMissing(coolers) == missedId)
                eraseId(coolers, missedId);
            else if (findMissing(o2Tanks) == missedId)
                eraseId(o2Tanks, missedId);
            else if (findMissing(h2Tanks) == missedId)
                eraseId(h2Tanks, missedId);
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
    float totalCoolerFlow = 0.0f, weightedCoolerTempSum = 0.0f, unweightedCoolerTempSum = 0.0f;
    float sumValvesO2 = 0.0f;
    float sumValvesH2 = 0.0f;

    int nCooler = 0, nStacks = 0, nO2 = 0, nH2 = 0;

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
        } else if (containsId(coolers, id)) {
            weightedCoolerTempSum += (msg.cooler().temperature() * msg.cooler().flow());
            totalCoolerFlow += msg.cooler().flow();
            unweightedCoolerTempSum += msg.cooler().temperature();
            nCooler++;
        } else if (containsId(o2Tanks, id)) {
            sumValvesO2 += msg.oxygen().valvepos();
            nO2++;
        } else if (containsId(h2Tanks, id)) {
            sumValvesH2 += msg.hydrogen().valvepos();
            nH2++;
        }
    }

    // Calcutions
    float avgCurrentDensity = (nStacks > 0) ? (sumStackCurrent / nStacks) : 0.0f;

    float expectedTotalWaterFlow = calculateWaterFlow(sumArea, avgCurrentDensity);
    float pressureWaterStack = sumWaterFlow - expectedTotalWaterFlow;

    float h2TotalFlow = calculateH2Flow(sumArea, avgCurrentDensity);
    float o2TotalFlow = calculateO2Flow(sumArea, avgCurrentDensity);

    //Stack temp
    float effectiveCoolantTemp = 25.0f; // Default ambient
    if (totalCoolerFlow > 0.0f) {
        effectiveCoolantTemp = weightedCoolerTempSum / totalCoolerFlow;
    } else if (nCooler > 0) {
        effectiveCoolantTemp = unweightedCoolerTempSum / nCooler;
    }

    // Send results
    for (const auto &id: module) {
        //Doesn't contain
        auto msgIt = std::ranges::find_if(messages, [&](const auto &p) { return p.first == id; });
        if (msgIt == messages.end())
            continue;
        //Current message
        auto &msg = msgIt->second;
        interface::controller::DataTypesOut result;

        // Stack
        if (containsId(stacks, id)) {
            result.mutable_stack()->set_coolanttemperature(effectiveCoolantTemp);

            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(result.stack().SerializeAsString()), zmq::send_flags::none);
        }

        // WaterTank
        else if (containsId(waterTanks, id)) {
            //Divide by ratio prevented
            float flowRatio = (sumWaterFlow > 0.0f) ? (msg.water().flow() / sumWaterFlow) : 1.0f;
            result.mutable_water()->set_pressure(pressureWaterStack * flowRatio);
            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(result.water().SerializeAsString()), zmq::send_flags::none);
        }
        //Cooler
        else if (containsId(coolers, id)) {
            if (nStacks > 0)
                result.mutable_cooler()->set_stacktemperature(sumStackTemp / nStacks);

            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(result.cooler().SerializeAsString()), zmq::send_flags::none);
        }
        //Oxygen
        else if (containsId(o2Tanks, id)) {
            result.mutable_oxygen()->set_incomingflowo2((sumValvesO2 > 0.0f)
                                                            ? o2TotalFlow * (msg.oxygen().valvepos() / sumValvesO2)
                                                            : o2TotalFlow / nO2);
            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(result.oxygen().SerializeAsString()), zmq::send_flags::none);
        }
        //Hydrogen
        else if (containsId(h2Tanks, id)) {
            result.mutable_hydrogen()->set_incomingflowh2((sumValvesH2 > 0.0f)
                                                              ? h2TotalFlow * (msg.hydrogen().valvepos() / sumValvesH2)
                                                              : h2TotalFlow / nH2);
            socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
            socket.send(zmq::buffer(result.hydrogen().SerializeAsString()), zmq::send_flags::none);
        }
    }
}

template
<typename T>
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

template
<typename T>
bool controller::Controller::containsId(const std::vector<T> &vec, const std::string &id) {
    return std::ranges::any_of(vec, [&](const T &d) { return d.id == id; });
}

template
<typename T>
std::vector<T>::iterator controller::Controller::findId(std::vector<T> &vec, const std::string &id) {
    return std::ranges::find_if(vec, [&](const T &d) { return d.id == id; });
}

template
<typename T>
void controller::Controller::eraseId(std::vector<T> &vec, const std::string &id) {
    std::erase_if(vec, [&](const T &d) { return d.id == id; });
}

float controller::Controller::calculateWaterFlow(float cellActiveArea, float cellCurrentDensity) {
    constexpr float F = 96485.0f; // C/mol
    constexpr float molarMass = 0.018f; // kg/mol

    float massFlow = (cellCurrentDensity * cellActiveArea / (2 * F)) * molarMass; // kg/s

    return massFlow * 1000.0f; // mL/s (because 1 kg ≈ 1 L)
}

float controller::Controller::calculateH2Flow(float area, float currentDensity) {
    constexpr float F = 96485.0f;
    constexpr float molarMass = 0.002f; // kg/mol  (H2)
    // 2 electrons per molecule → denominator stays 2*F
    float massFlow = (currentDensity * area / (2 * F)) * molarMass;
    return massFlow * 1000.0f; // mL/s
}

float controller::Controller::calculateO2Flow(float area, float currentDensity) {
    constexpr float F = 96485.0f;
    constexpr float molarMass = 0.032f; // kg/mol  (O2)
    // 4 electrons per O₂ molecule → denominator is 4*F
    float massFlow = (currentDensity * area / (4 * F)) * molarMass;
    return massFlow * 1000.0f; // mL/s
}
