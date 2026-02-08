#pragma once
#include <atomic>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>


namespace simulation {
    /**
    * @brief Simulation interface providing time-based value updates
    */
    class IUpdatable {
    public:
        virtual ~IUpdatable() = default;

        virtual void update() = 0;
    };

    /**
    * @brief Class managing data updates
    */
    class UpdateService {
    private:
        std::vector<std::shared_ptr<IUpdatable> > objects;
        std::chrono::milliseconds interval;
        std::atomic<bool> running;
        std::thread worker;
        std::mutex mtx;

        void run();

    public:
        explicit UpdateService(std::chrono::milliseconds interval);

        ~UpdateService();

        void registerObject(const std::shared_ptr<IUpdatable> &obj);
        void removeObject(const std::shared_ptr<IUpdatable> &obj);
    };
}
