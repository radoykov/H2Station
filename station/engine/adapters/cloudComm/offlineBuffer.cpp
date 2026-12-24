#include "offlineBuffer.h"
#include <algorithm>

adapters::OfflineBuffer::OfflineBuffer(std::size_t capacity, std::chrono::seconds maxAge)
    : maxMessages(std::max<std::size_t>(1, capacity)),
      maxAge(maxAge) {}

void adapters::OfflineBuffer::push(OutboundMessage msg) {
    if (queue.size() >= maxMessages) {
        queue.pop_front();
        ++dropped;
    }
    queue.push_back(std::move(msg));
}

void adapters::OfflineBuffer::dropExpired(std::chrono::steady_clock::time_point now) {
    while (!queue.empty() && now - queue.front().queuedAt > maxAge) {
        queue.pop_front();
        ++dropped;
    }
}

bool adapters::OfflineBuffer::empty() const { return queue.empty(); }

std::size_t adapters::OfflineBuffer::size() const { return queue.size(); }

std::size_t adapters::OfflineBuffer::capacity() const { return maxMessages; }

const adapters::OutboundMessage &adapters::OfflineBuffer::front() const { return queue.front(); }

void adapters::OfflineBuffer::pop() { queue.pop_front(); }

std::uint64_t adapters::OfflineBuffer::droppedTotal() const { return dropped; }
