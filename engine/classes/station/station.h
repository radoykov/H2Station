#pragma once
#include <memory>
#include <vector>
#include "classes/stack/stack.h"

namespace software {
    class Station {
    private:
        std::vector<std::unique_ptr<software::Stack> > stacks;

    public:
        Station();

        explicit Station(std::vector<std::unique_ptr<software::Stack> > arr);
        int getSth();
    };
}