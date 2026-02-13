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
        /**
        * @brief Updates properties in the derived class
        */
        virtual void update() = 0;

    public:
        UpdateObj();

        virtual ~UpdateObj();

        /**
        * @brief Begins simulation continulously
        * @param interval The duration of pause between updates
        */
        void startSim(std::chrono::seconds interval);

        /**
        * @brief Shut down the whole simulation
        */
        void stopSim();

        /**
        * @return Returns the interval time
        */
        std::chrono::seconds getTimeInterval();
    };
}
