// #include <iostream>
// #include <thread>
// #include <csignal>
// #include <atomic>
// #include <memory>
// #include <chrono>
#include "telemetry.pb.h"
#include "adapters/actions.h"
#include "adapters/metrics.h"

//
// #include "adapters/comnMetrics/zmqMetrics.h"
// #include "adapters/comnAction/zmqAction.h"
// #include "adapters/jsonConfig.h"
//
// #include "core/watchdogCore.h"
// #include "core/engineCore.h"
//
// #include "createStation/createStation.h"
//
// static std::atomic<bool> shutdownRequested{false};
//
// void onSignal(int) { shutdownRequested = true; }
//
// int main() {
//     std::signal(SIGINT, onSignal);
//     std::signal(SIGTERM, onSignal);
//
//     adapters::JsonConfig config(PATH_CONFIG);
//     adapters::ZmqMetrics metrics("5000");
//     adapters::ZmqCommand action("5001");
//
//     auto station = createStation(command.getActions(), metrics.getStore());
//
//     core::WatchdogCore watchdog(metrics, config);
//     core::EngineCore engine(metrics, command, config, std::move(station));
//
//
//     std::thread watchdogThread([&] { watchdog.run(); });
//     std::thread engineThread([&] { engine.run(); });
//
//     while (!shutdownRequested)
//         std::this_thread::sleep_for(std::chrono::milliseconds(200));
//
//
//     watchdog.requestStop();
//     engine.requestStop();
//
//     watchdogThread.join();
//     engineThread.join();
//
//     return 0;
// }
// main.cpp
#include "adapters/metrics.h"
#include "adapters/actions.h"

int main() {
    adapters::Metrics metrics;
    metrics.initCommunication("5001");

    adapters::Actions actions;
    actions.initCommunication("5000");

    // test loop
    while (true) {
        auto [topic, envelope] = metrics.get();
        if (topic == "stack_hw_02") {
            std::cout << "g: " <<envelope.stack().currentdensity() << std::endl;
        }

        interface::commands::CommandEnvelope cmd;

        // access mutable inner message, set fields
        cmd.mutable_stack()->set_command(interface::commands::Stack::SetCurrentDensity);
        cmd.mutable_stack()->set_value(2.0f);

        // send only the inner message
        actions.sendData("stack_hw_02", cmd);
    }

    return 0;
}