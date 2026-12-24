#pragma once
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>

namespace adapters {
    /** @brief An MQTT message waiting to be sent. */
    struct OutboundMessage {
        std::string topic;
        std::string payload;
        int qos{1};
        bool retained{false};
        std::chrono::steady_clock::time_point queuedAt{};
    };

    /**
     * @brief Bounded FIFO of messages held while the broker is unreachable.
     *
     *   - capacity: when full, the oldest message is dropped
     *   - max age:  stale messages are dropped instead of replayed
     *
     * Not thread-safe; CloudComm guards it with a mutex.
     */
    class OfflineBuffer {
    private:
        std::deque<OutboundMessage> queue;
        std::size_t maxMessages;
        std::chrono::seconds maxAge;
        std::uint64_t dropped{0};

    public:
        OfflineBuffer(std::size_t capacity, std::chrono::seconds maxAge);

        /** Append a message; evicts the oldest one if the buffer is full. */
        void push(OutboundMessage msg);

        /** Drop everything queued before now - maxAge. */
        void dropExpired(std::chrono::steady_clock::time_point now);

        bool empty() const;
        std::size_t size() const;
        std::size_t capacity() const;

        /** Oldest message; only valid while !empty(). */
        const OutboundMessage &front() const;

        /** Remove the oldest message once it has been handed to the broker. */
        void pop();

        /** Messages lost to overflow or expiry since construction. */
        std::uint64_t droppedTotal() const;
    };
}
