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
}
