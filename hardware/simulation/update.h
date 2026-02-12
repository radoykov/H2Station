#pragma once
#include <atomic>
#include <thread>

namespace simulation {
    /**
    * @brief Class managing data updates
    */
    class UpdateObj {
    private:
        std::atomic<bool> running;
        std::thread worker;
        std::chrono::seconds interval;

    protected:
        virtual void update() = 0;

    public:
        UpdateObj();

        ~UpdateObj();

        void startSim(std::chrono::seconds interval);

        void stopSim();


        std::chrono::seconds getTimeInterval();
    };
}
