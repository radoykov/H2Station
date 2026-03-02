#pragma once
#include <chrono>

namespace update {
    /**
    * @brief Update interface
    */
    class IUpdate {
    public:
        virtual ~IUpdate() = default;

        //Function updating the class properties
        virtual void updateObj() = 0;
    };

    class Update {
    private:
        std::chrono::milliseconds time;

    public:
        Update();

        ~Update();

        void initUpdate(std::chrono::milliseconds time);
        std::chrono::milliseconds getUpdateTime();
    };
}
