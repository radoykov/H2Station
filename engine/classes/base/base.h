#pragma once
#include <iostream>

namespace software {
    template<typename T>
    class Base {
    private:
    protected:
        std::unique_ptr<T> props;

    public:
        Base() : props(nullptr) {
        }

        explicit Base(std::unique_ptr<T> s) : props(std::move(s)) {
        }

        ~Base() {
        }
    };
}
