#pragma once
#include <memory>

template<typename T, typename U>
struct Composed {
    std::unique_ptr<T> softwareConfig;
    std::unique_ptr<U> hardwareConfig;

    Composed(std::unique_ptr<T> s,
             std::unique_ptr<U> h)
        : softwareConfig(std::move(s)), hardwareConfig(std::move(h)) {
    }

    // Delete copy constructor
    Composed(const Composed &) = delete;

    Composed &operator=(const Composed &) = delete;

    // Create movable copy constructors for unique ptrs
    Composed(Composed &&) = default;

    Composed &operator=(Composed &&) = default;
};
