#include <gtest/gtest.h>
#include <atomic>
#include <chrono>
#include <memory>
#include <thread>
#include <zmq_addon.hpp>
#include "controller.pb.h"
#include "fuel/water.h"
#include "telemetry.pb.h"

namespace {
    constexpr float kTightestLimitBar = 6.0f; // engine config of water tank 1

    std::unique_ptr<hardwareConfig::WaterStructure> waterConfig() {
        auto config = std::make_unique<hardwareConfig::WaterStructure>();
        config->mqId = "water_test";
        return config;
    }

    // Plays the controller for one tick and reports the given water surplus
    void reportSurplus(zmq::socket_t &controller, float surplus) {
        zmq::message_t id, payload;
        const auto send = [&](const google::protobuf::Message &msg) {
            controller.send(zmq::buffer(id.to_string()), zmq::send_flags::sndmore);
            controller.send(zmq::buffer(msg.SerializeAsString()), zmq::send_flags::none);
        };

        if (!controller.recv(id) || !controller.recv(payload)) return; // hello
        interface::controller::HandshakeMsg ack;
        ack.set_type(interface::controller::HandshakeMsg::ACK);
        send(ack);
        send(interface::controller::Clock());

        if (!controller.recv(id) || !controller.recv(payload)) return; // module data
        interface::controller::WaterTankDataOut reply;
        reply.set_pressure(surplus);
        send(reply);
    }
}

TEST(WaterTest, FullFeedWithoutConsumptionSettlesInsideTheSafetyLimit) {
    zmq::context_t ctx{1};
    zmq::socket_t controller{ctx, zmq::socket_type::router};
    controller.set(zmq::sockopt::rcvtimeo, 5000);
    controller.bind("tcp://127.0.0.1:45743");
    std::thread tick([&] { reportSurplus(controller, 60.0f); });

    hardware::Water water(waterConfig());
    const bool connected = water.sync.initSynchronizer("45743");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    water.sync.checkForMsg();
    tick.join();
    ASSERT_TRUE(connected);

    water.update(60'000);
    const float settled = water.getPressure();
    water.update(3'600'000);

    EXPECT_NEAR(settled, 5.4f, 0.01f);
    EXPECT_NEAR(water.getPressure(), settled, 0.01f);
    EXPECT_LT(water.getPressure(), kTightestLimitBar);
}

TEST(WaterTest, PressureSpikeDecaysTheSameInOneStepOrMany) {
    hardware::Water once(waterConfig());
    hardware::Water stepped(waterConfig());
    once.setPressure(20.0f);
    stepped.setPressure(20.0f);

    once.update(2000);
    for (int i = 0; i < 100; ++i) stepped.update(20);

    EXPECT_LT(once.getPressure(), 20.0f);
    EXPECT_GT(once.getPressure(), kTightestLimitBar); // still a visible fault two seconds later
    EXPECT_NEAR(once.getPressure(), stepped.getPressure(), 0.01f);
}

TEST(WaterTest, MainsValveKeepsTheTankFromRunningDry) {
    hardware::Water water(waterConfig());
    water.setFlow(60.0f);

    for (int second = 0; second < 3600; ++second) {
        water.update(1000);
        ASSERT_GT(water.getLevel(), 5.0f);
        ASSERT_LE(water.getLevel(), 10.0f);
    }
}

TEST(WaterTest, TelemetryReportsPressure) {
    zmq::context_t ctx{1};
    zmq::socket_t engine{ctx, zmq::socket_type::sub};
    engine.set(zmq::sockopt::subscribe, "");
    engine.set(zmq::sockopt::rcvtimeo, 50);
    engine.bind("tcp://127.0.0.1:45744");

    hardware::Water water(waterConfig());
    water.setPressure(7.5f);
    water.telemetry.startTransmittingTelemetry("45744");

    // Like a running module, keep publishing: PUB/SUB may drop the first frames
    zmq::message_t id, payload;
    bool received = false;
    for (int i = 0; i < 40 && !received; ++i) {
        water.telemetry.send();
        received = engine.recv(id).has_value();
    }
    ASSERT_TRUE(received);
    ASSERT_TRUE(engine.recv(payload));
    interface::telemetry::FuelTank frame;
    ASSERT_TRUE(frame.ParseFromArray(payload.data(), static_cast<int>(payload.size())));
    EXPECT_FLOAT_EQ(frame.pressure(), 7.5f);
}
