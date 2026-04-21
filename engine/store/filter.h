#pragma once
#include <deque>
#include <numeric>

namespace store
{
    template <typename T, int N>
    class RollingAvg
    {
        std::deque<T> buf;

    public:
        RollingAvg() = default;

        ~RollingAvg() = default;

        void push(T val)
        {
            buf.push_back(val);
            if (static_cast<int>(buf.size()) > N) buf.pop_front();
        }

        T get() const
        {
            if (buf.empty()) return T{};
            return std::accumulate(buf.begin(), buf.end(), T{}) / static_cast<T>(buf.size());
        }

        bool ready() const { return static_cast<int>(buf.size()) >= N; }
    };
}
