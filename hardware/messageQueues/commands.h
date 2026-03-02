#pragma once

#include <thread>
#include <zmq_addon.hpp>

namespace messageQueues {
    class Commands {
        private:
        public:
        Commands();
        ~Commands();

        void initCommandQ();
        void destroyCommandQ();

    };
}