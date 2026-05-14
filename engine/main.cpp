#include <iostream>
#include <thread>
#include <csignal>
#include <atomic>
#include <memory>
#include <chrono>

#include "adapters/metrics.h"
#include "adapters/actions.h"
#include "store/metrics_store.h"

static std::atomic shutdownRequested{false};

void onSignal(int) { shutdownRequested = true; }

int main() {
    std::signal(SIGINT, onSignal);
    std::signal(SIGTERM, onSignal);

    // Build ports first, init comms, then move into store
    auto metrics = std::make_unique<adapters::Metrics>();
    auto actions = std::make_unique<adapters::Actions>();

    metrics->initCommunication("5001");
    actions->initCommunication("5000");

    // Store owns both ports after this — don't touch metrics/actions again
    auto store = std::make_shared<store::Store>(std::move(metrics), std::move(actions));

    // run() is the blocking receive loop — lives on its own thread
    std::thread storeThread([&] { store->run(); });

    // Your software classes / engine would go here, all sharing the same store
    // e.g. H2 h2(std::make_unique<softwareConfig::H2Struct>(...), store);

    while (!shutdownRequested)
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

    store->stop();
    storeThread.join();

    return 0;
}