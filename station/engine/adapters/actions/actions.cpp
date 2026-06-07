#include "actions.h"

adapters::Actions::Actions() : ctx(1), socket(ctx, zmq::socket_type::router), errorACK(false) {
    connectionOrBindTime = 500;
    pollMsgsTime = 400;
}

adapters::Actions::~Actions() override {
    socket.close();
    ctx.shutdown();
    ctx.close();
}

void adapters::Actions::initCommunication(const std::string &port) {
    socket.bind("tcp://127.0.0.1:" + port);
    //Wait for connection
    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(connectionOrBindTime)));
}

void adapters::Actions::sendData(const std::string &mqId, interface::commands::CommandEnvelope cmd) override {
    if (!this->socket) return;

    // serialize only the inner message based on what's set
    std::string payload;
    switch (cmd.payload_case()) {
        case interface::commands::CommandEnvelope::kStack: payload = cmd.stack().SerializeAsString();
            break;
        case interface::commands::CommandEnvelope::kWater: payload = cmd.water().SerializeAsString();
            break;
        case interface::commands::CommandEnvelope::kHydrogen: payload = cmd.hydrogen().SerializeAsString();
            break;
        case interface::commands::CommandEnvelope::kOxygen: payload = cmd.oxygen().SerializeAsString();
            break;
        default: return;
    }

    socket.send(zmq::buffer(mqId), zmq::send_flags::sndmore);
    socket.send(zmq::buffer(payload), zmq::send_flags::none);

    //Recv ACK
    int times = 0;
    bool recv = false;
    while (times < 3 && !recv) {
        zmq::pollitem_t items[] = {{socket, 0, ZMQ_POLLIN, 0}};
        if (zmq::poll(items, 1, std::chrono::milliseconds(static_cast<int>(pollMsgsTime))) > 0
            && (items[0].revents & ZMQ_POLLIN)) {
            zmq::message_t id, msg;
            (void) socket.recv(id, zmq::recv_flags::none);
            (void) socket.recv(msg, zmq::recv_flags::none);

            interface::commands::ModuleACK ackRecv;
            if (ackRecv.ParseFromArray(msg.data(), msg.size())) {
                recv = true;
            }
        }
        times++;
    }
    if (!recv) errorACK = true;
}

//Send data callback
bool adapters::Actions::getErrorACKFlag() const override {
    return errorACK;
}

std::string adapters::Actions::getEmergencyMsg() override {
    zmq::message_t id, payload;

    if (!socket.recv(id, zmq::recv_flags::dontwait)) return "";
    (void) socket.recv(payload, zmq::recv_flags::none);

    interface::commands::HardwareMsg msg;
    if (!msg.ParseFromArray(payload.data(), payload.size())) return "";

    return msg.errormsg();
}
