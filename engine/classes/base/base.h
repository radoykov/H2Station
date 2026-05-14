#pragma once
#include <memory>
#include <string>
#include "../../store/metrics_store.h"

namespace software {
    /**
     * @brief Base class for all engine-side software representations.
     * @tparam T  Config struc
     * @tparam U Store interface
     */
    template<typename T, typename U>
    class Base {
    protected:
        std::unique_ptr<T> props;
        std::shared_ptr<U> store;

    public:
        Base() = default;

        Base(std::unique_ptr<T> cfg, std::shared_ptr<U> st)
            : props(std::move(cfg)), store(std::move(st)) {
        }

        virtual ~Base() = default;

        const std::string &getId() const { return props->mqId; }
    };
}
