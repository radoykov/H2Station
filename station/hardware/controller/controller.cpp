#include "controller.h"
#include <algorithm>
#include <chrono>
#include <optional>
#include <thread>
#include "messageQueues/endpoint.h"
#include "timer/timer.h"

namespace {
    constexpr float kFaraday = 96485.0f; // C/mol
    constexpr float kWaterMolarMass = 0.018f; // kg/mol
    constexpr float kH2MolarMass = 0.002f; // kg/mol
    constexpr float kO2MolarMass = 0.032f; // kg/mol
    // Electrons transferred per produced/consumed molecule
    constexpr float kElectronsPerH2 = 2.0f;
    constexpr float kElectronsPerO2 = 4.0f;
    // kg/s -> mL/s, taking 1 kg as 1 L
    constexpr float kMlPerKg = 1000.0f;
    // Coolant temperature assumed when no cooler reports
    constexpr float kAmbientTemperature = 25.0f; // deg C

    bool idContains(const std::string &id, const char *kind) {
        return id.find(kind) != std::string::npos;
    }

    // The module kind is encoded in its id, e.g. "stack_hw_01_1"
    std::optional<controller::ModuleKind> kindFromId(const std::string &id) {
        using controller::ModuleKind;
        if (idContains(id, "stack")) return ModuleKind::Stack;
        if (idContains(id, "water")) return ModuleKind::Water;
        if (idContains(id, "cooler")) return ModuleKind::Cooler;
        if (idContains(id, "o2")) return ModuleKind::Oxygen;
        if (idContains(id, "h2")) return ModuleKind::Hydrogen;
        return std::nullopt;
    }

    // Molar flow from Faraday's law converted to a volumetric flow
    float faradayFlowMl(float area, float currentDensity, float electronsPerMolecule, float molarMass) {
        const float molPerSecond = currentDensity * area / (electronsPerMolecule * kFaraday);
        return molPerSecond * molarMass * kMlPerKg;
    }
}

controller::Controller::Controller(std::unique_ptr<hardwareConfig::LinksStructure> linksParam)
    : ctx(1), socket(ctx, zmq::socket_type::router), links(std::move(linksParam)) {
    const timer::Timer timer;
    connectionOrBindTime = timer.data->connectionOrBind;
    pollMsgsTime = timer.data->pollMsgs;
}

controller::Controller::~Controller() {
    socket.close();
    ctx.shutdown();
    ctx.close();
}

void controller::Controller::initConnection(const std::string &port) {
    socket.bind(messageQueues::tcpEndpoint(port));
    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));
}

void controller::Controller::destroyConnection() {
    socket.close();
}

void controller::Controller::sendClock() {
    handshakes();

    // Only this tick's replies count
    messages.clear();
    for (const auto &module: modules) sendClockTo(module.id);

    const std::size_t expected = modules.size();
    recvMessages(expected);
    trackMissingModules(expected);
    sendMessages();
}

void controller::Controller::handshakes() {
    zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
    zmq::message_t identity, payload;

    while (zmq::poll(items, 1, handshakeTimeout()) > 0 && (items[0].revents & ZMQ_POLLIN)) {
        if (!socket.recv(identity) || !socket.recv(payload)) continue;
        answerHello(identity.to_string(), payload);
    }
}

std::chrono::milliseconds controller::Controller::handshakeTimeout() const {
    // While every module answers, only take what is already queued: waiting here would hold back the tick
    const bool allAnswering = !modules.empty() && missedCount == 0;
    return std::chrono::milliseconds(allAnswering ? 0 : static_cast<int>(pollMsgsTime));
}

void controller::Controller::answerHello(const std::string &id, const zmq::message_t &payload) {
    interface::controller::HandshakeMsg hello;
    if (!hello.ParseFromArray(payload.data(), static_cast<int>(payload.size()))) return;
    if (hello.type() != interface::controller::HandshakeMsg::Hello) return;
    if (!registerModule(id, hello.cellactivearea())) return;

    interface::controller::HandshakeMsg ack;
    ack.set_type(interface::controller::HandshakeMsg::ACK);
    sendTo(id, ack);
}

bool controller::Controller::registerModule(const std::string &id, float cellActiveArea) {
    const auto kind = kindFromId(id);
    if (!kind) return false;
    if (findModule(id)) return true;

    const float area = *kind == ModuleKind::Stack ? cellActiveArea : 0.0f;
    const auto pos = std::ranges::upper_bound(modules, *kind, {}, &ModuleEntry::kind);
    modules.insert(pos, {id, *kind, area});
    return true;
}

void controller::Controller::recvMessages(std::size_t expected) {
    if (expected == 0) return;

    zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
    zmq::message_t identity, payload;
    const auto start = std::chrono::steady_clock::now();
    const auto timeout = std::chrono::milliseconds(static_cast<int>(pollMsgsTime));

    while (messages.size() < expected) {
        const auto elapsed = std::chrono::steady_clock::now() - start;
        if (elapsed >= timeout) break;

        const auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(timeout - elapsed);
        if (zmq::poll(items, 1, remaining) <= 0 || !(items[0].revents & ZMQ_POLLIN)) continue;
        if (!socket.recv(identity) || !socket.recv(payload)) continue;

        const std::string id = identity.to_string();
        if (findModule(id)) {
            storeMessage(id, payload);
        } else {
            answerHello(id, payload); // a module that connected mid-tick; it is clocked from the next one
        }
    }
}

bool controller::Controller::storeMessage(const std::string &id, const zmq::message_t &payload) {
    const auto *module = findModule(id);
    if (!module) return false;

    const void *data = payload.data();
    const auto size = static_cast<int>(payload.size());
    interface::controller::DataTypesIn message;

    bool parsed = false;
    switch (module->kind) {
        case ModuleKind::Stack: parsed = message.mutable_stack()->ParseFromArray(data, size); break;
        case ModuleKind::Water: parsed = message.mutable_water()->ParseFromArray(data, size); break;
        case ModuleKind::Cooler: parsed = message.mutable_cooler()->ParseFromArray(data, size); break;
        case ModuleKind::Oxygen: parsed = message.mutable_oxygen()->ParseFromArray(data, size); break;
        case ModuleKind::Hydrogen: parsed = message.mutable_hydrogen()->ParseFromArray(data, size); break;
    }

    if (parsed) messages.emplace_back(id, std::move(message));
    return parsed;
}

void controller::Controller::trackMissingModules(std::size_t expected) {
    if (messages.size() == expected) {
        missedCount = 0;
        missedId.clear();
        return;
    }

    if (missedCount == 0) {
        missedId = findMissing();
        missedCount++;
    } else if (missedCount >= kMaxMissedTicks) {
        if (!missedId.empty() && findMessage(missedId) == nullptr) {
            eraseModule(missedId);
        }
        missedCount = 0;
        missedId.clear();
    } else {
        missedCount++;
    }
}

std::string controller::Controller::findMissing() const {
    for (const auto &module: modules) {
        if (!findMessage(module.id)) return module.id;
    }
    return {};
}

void controller::Controller::eraseModule(const std::string &id) {
    std::erase_if(modules, [&id](const ModuleEntry &module) { return module.id == id; });
}

void controller::Controller::sendMessages() {
    if (!links) return;

    for (const auto &module: links->modules) {
        processModule(module);
    }
}

void controller::Controller::processModule(const std::vector<std::string> &module) {
    float sumStackCurrentDensity = 0.0f, sumStackTemperature = 0.0f, sumArea = 0.0f;
    float sumWaterFlow = 0.0f;
    float totalCoolerFlow = 0.0f, weightedCoolerTempSum = 0.0f, coolerTempSum = 0.0f;
    float sumValvesO2 = 0.0f, sumValvesH2 = 0.0f;
    int nCoolers = 0, nStacks = 0, nO2 = 0, nH2 = 0;

    // Collect this tick's data of the production line
    for (const auto &id: module) {
        const auto *msg = findMessage(id);
        const auto *entry = findModule(id);
        if (!msg || !entry) continue;

        switch (entry->kind) {
            case ModuleKind::Stack:
                sumStackCurrentDensity += msg->stack().cellcurrentdensity();
                sumStackTemperature += msg->stack().temperature();
                sumArea += entry->cellActiveArea;
                nStacks++;
                break;
            case ModuleKind::Water:
                sumWaterFlow += msg->water().flow();
                break;
            case ModuleKind::Cooler:
                weightedCoolerTempSum += msg->cooler().temperature() * msg->cooler().flow();
                totalCoolerFlow += msg->cooler().flow();
                coolerTempSum += msg->cooler().temperature();
                nCoolers++;
                break;
            case ModuleKind::Oxygen:
                sumValvesO2 += msg->oxygen().valvepos();
                nO2++;
                break;
            case ModuleKind::Hydrogen:
                sumValvesH2 += msg->hydrogen().valvepos();
                nH2++;
                break;
        }
    }

    const float avgCurrentDensity = nStacks > 0 ? sumStackCurrentDensity / nStacks : 0.0f;
    const float waterSurplus = sumWaterFlow - calculateWaterFlow(sumArea, avgCurrentDensity);
    const float h2TotalFlow = calculateH2Flow(sumArea, avgCurrentDensity);
    const float o2TotalFlow = calculateO2Flow(sumArea, avgCurrentDensity);

    // Flow-weighted coolant temperature; plain average when all pumps are off
    float coolantTemperature = kAmbientTemperature;
    if (totalCoolerFlow > 0.0f) {
        coolantTemperature = weightedCoolerTempSum / totalCoolerFlow;
    } else if (nCoolers > 0) {
        coolantTemperature = coolerTempSum / nCoolers;
    }

    // Answer every module that reported this tick
    for (const auto &id: module) {
        const auto *msg = findMessage(id);
        const auto *entry = findModule(id);
        if (!msg || !entry) continue;

        switch (entry->kind) {
            case ModuleKind::Stack: {
                interface::controller::StackDataOut reply;
                reply.set_coolanttemperature(coolantTemperature);
                sendTo(id, reply);
                break;
            }
            case ModuleKind::Water: {
                // Each tank feels the surplus in proportion to its share of the flow
                const float flowShare = sumWaterFlow > 0.0f ? msg->water().flow() / sumWaterFlow : 1.0f;
                interface::controller::WaterTankDataOut reply;
                reply.set_pressure(waterSurplus * flowShare);
                sendTo(id, reply);
                break;
            }
            case ModuleKind::Cooler: {
                interface::controller::CoolerDataOut reply;
                if (nStacks > 0) reply.set_stacktemperature(sumStackTemperature / nStacks);
                sendTo(id, reply);
                break;
            }
            case ModuleKind::Oxygen: {
                // Produced gas is split by valve opening; evenly while all valves are closed
                interface::controller::OxygenDataOut reply;
                reply.set_incomingflowo2(sumValvesO2 > 0.0f ? o2TotalFlow * (msg->oxygen().valvepos() / sumValvesO2)
                                                            : o2TotalFlow / nO2);
                sendTo(id, reply);
                break;
            }
            case ModuleKind::Hydrogen: {
                interface::controller::HydrogenDataOut reply;
                reply.set_incomingflowh2(sumValvesH2 > 0.0f ? h2TotalFlow * (msg->hydrogen().valvepos() / sumValvesH2)
                                                            : h2TotalFlow / nH2);
                sendTo(id, reply);
                break;
            }
        }
    }
}

void controller::Controller::sendClockTo(const std::string &id) {
    sendTo(id, interface::controller::Clock());
}

void controller::Controller::sendTo(const std::string &id, const google::protobuf::Message &msg) {
    socket.send(zmq::buffer(id), zmq::send_flags::sndmore);
    socket.send(zmq::buffer(msg.SerializeAsString()), zmq::send_flags::none);
}

const interface::controller::DataTypesIn *controller::Controller::findMessage(const std::string &id) const {
    const auto it = std::ranges::find(messages, id, &decltype(messages)::value_type::first);
    return it == messages.end() ? nullptr : &it->second;
}

const controller::ModuleEntry *controller::Controller::findModule(const std::string &id) const {
    const auto it = std::ranges::find(modules, id, &ModuleEntry::id);
    return it == modules.end() ? nullptr : &*it;
}

float controller::Controller::calculateWaterFlow(float area, float currentDensity) {
    // Water is consumed at the same molar rate as hydrogen is produced
    return faradayFlowMl(area, currentDensity, kElectronsPerH2, kWaterMolarMass);
}

float controller::Controller::calculateH2Flow(float area, float currentDensity) {
    return faradayFlowMl(area, currentDensity, kElectronsPerH2, kH2MolarMass);
}

float controller::Controller::calculateO2Flow(float area, float currentDensity) {
    return faradayFlowMl(area, currentDensity, kElectronsPerO2, kO2MolarMass);
}
