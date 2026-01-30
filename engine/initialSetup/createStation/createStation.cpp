#include "createStation.h"
#include "./classes/stack/stack.h"
#include "core/stack.h"
#include "./initialSetup/readConfigs/read.h"

std::unique_ptr<software::Station> createStation() {
    //Construct classes
    auto array = read();
    //Create variable stored in class Station
    std::vector<std::unique_ptr<software::Stack> > stacks;

    for (auto &obj: array) {
        //Creating engine class Station
        auto stack = software::Stack(std::move(obj.sConfig), std::make_unique<hardware::CellStack>(std::move(obj.hConfig)));
        //Add stack to master class
        stacks.emplace_back(std::make_unique<software::Stack>(std::move(stack)));
    }

    //Create Station class
    auto master = std::make_unique<software::Station>(std::move(stacks));
    return master;
}