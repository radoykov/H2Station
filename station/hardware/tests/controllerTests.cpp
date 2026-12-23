#include <gtest/gtest.h>
#include <atomic>
#include <chrono>
#include <memory>
#include <string>
#include <thread>
#include <zmq_addon.hpp>
#include "controller/controller.h"
#include "controller.pb.h"

// Drives a real Controller over loopback ZeroMQ, with the module side played by hand.

namespace {
    using namespace std::chrono_literals;

    class FakeStack {
    private:
        zmq::context_t ctx{1};
        zmq::socket_t socket{ctx, zmq::socket_type::dealer};

    public:
        FakeStack(const std::string &id, const std::string &port) {
            socket.set(zmq::sockopt::routing_id, id);
            socket.set(zmq::sockopt::rcvtimeo, 5000);
            socket.set(zmq::sockopt::linger, 0);
            socket.connect("tcp://127.0.0.1:" + port);
        }

        bool receive() {
            zmq::message_t msg;
            return static_cast<bool>(socket.recv(msg));
        }

        template<typename Message>
        bool receiveInto(Message &message) {
            zmq::message_t msg;
            return socket.recv(msg) && message.ParseFromArray(msg.data(), static_cast<int>(msg.size()));
        }

        bool receiveAck() {
            zmq::message_t msg;
            if (!socket.recv(msg)) return false;
            interface::controller::HandshakeMsg reply;
            return reply.ParseFromArray(msg.data(), static_cast<int>(msg.size())) &&
                   reply.type() == interface::controller::HandshakeMsg::ACK;
        }

        void sendHello() {
            interface::controller::HandshakeMsg hello;
            hello.set_type(interface::controller::HandshakeMsg::Hello);
            hello.set_cellactivearea(300.0f);
            socket.send(zmq::buffer(hello.SerializeAsString()), zmq::send_flags::none);
        }

        void sendData() {
            interface::controller::StackDataIn data;
            data.set_cellcurrentdensity(1.0f);
            data.set_temperature(60.0f);
            socket.send(zmq::buffer(data.SerializeAsString()), zmq::send_flags::none);
        }
    };

    std::unique_ptr<controller::Controller> makeController(const std::string &port) {
        auto links = std::make_unique<hardwareConfig::LinksStructure>();
        links->modules = {{"stack_a", "stack_b"}};
        auto controller = std::make_unique<controller::Controller>(std::move(links));
        controller->initConnection(port);
        return controller;
    }
}

TEST(ControllerTest, TicksDoNotWaitForNewModulesWhileAllAnswer) {
    constexpr int kTicks = 3;
    const auto controller = makeController("45741");

    std::atomic<int> answered = 0;
    std::atomic<bool> registered = false;
    std::thread module([&] {
        FakeStack stack("stack_a", "45741");
        stack.sendHello();
        registered = stack.receiveAck();
        for (int i = 0; registered && i <= kTicks; ++i) {
            if (!stack.receive()) return; // clock
            stack.sendData();
            if (!stack.receive()) return; // coolant temperature
            ++answered;
        }
    });

    controller->sendClock(); // registers the module
    const auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < kTicks; ++i) controller->sendClock();
    const auto elapsed = std::chrono::steady_clock::now() - start;
    module.join();

    EXPECT_TRUE(registered);
    EXPECT_EQ(answered, kTicks + 1);
    EXPECT_LT(elapsed, 1s);
}

TEST(ControllerTest, AcknowledgesModuleThatConnectsDuringATick) {
    const auto controller = makeController("45742");

    std::atomic<bool> lateAcknowledged = false;
    std::thread modules([&] {
        FakeStack first("stack_a", "45742");
        first.sendHello();
        if (!first.receiveAck() || !first.receive()) return; // clock: the controller now waits for our data

        FakeStack late("stack_b", "45742");
        late.sendHello();
        std::this_thread::sleep_for(300ms);
        first.sendData();
        lateAcknowledged = late.receiveAck();
    });

    controller->sendClock();
    modules.join();

    EXPECT_TRUE(lateAcknowledged);
}

TEST(ControllerTest, AcknowledgesARestartedModuleItStillKnows) {
    const auto controller = makeController("45745");

    std::atomic<bool> secondRunAcknowledged = false;
    std::thread module([&] {
        FakeStack stack("stack_a", "45745");
        stack.sendHello();
        if (!stack.receiveAck() || !stack.receive()) return; // clock
        stack.sendHello(); // restarted instead of answering
        secondRunAcknowledged = stack.receiveAck();
    });

    controller->sendClock();
    module.join();

    EXPECT_TRUE(secondRunAcknowledged);
}

TEST(ControllerTest, StackLearnsTheCoolantTemperature) {
    const auto controller = makeController("45746");

    interface::controller::StackDataOut reply;
    bool answered = false;
    std::thread module([&] {
        FakeStack stack("stack_a", "45746");
        stack.sendHello();
        if (!stack.receiveAck() || !stack.receive()) return;
        stack.sendData();
        answered = stack.receiveInto(reply);
    });

    controller->sendClock();
    module.join();

    ASSERT_TRUE(answered);
    EXPECT_FLOAT_EQ(reply.coolanttemperature(), 25.0f); // no cooler reports
    EXPECT_FLOAT_EQ(reply.coolantflow(), 0.0f);
}
