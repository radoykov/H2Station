/*#include "createStation.h"
#include "./classes/stack/stack.h"
#include "core/stack.h"
#include "fuel/water.h"
#include "./initialSetup/readConfigs/read.h"

template<typename T, typename U, typename V, typename W>
std::vector<std::unique_ptr<V> > helperFunc(std::string jsonKey, const char *path) {
    //Get data
    auto arr = read<T, U>(jsonKey, path);

    //Create return vector
    auto result = std::vector<std::unique_ptr<V> >();

    //Go through all objects
    for (auto &obj: arr) {
        auto classX = std::make_unique<V>(std::move(obj.softwareConfig),
                                          std::make_unique<W>(std::move(obj.hardwareConfig)));
        result.emplace_back(std::move(classX));
    }
    return result;
}

std::unique_ptr<software::Station> createStation() {
    auto master = std::make_unique<software::Station>();
    //Set stacks
    master->setStackVector(
        helperFunc<softwareConfig::StackStruct, hardwareConfig::CellStackStructure, software::Stack,
            hardware::CellStack>("stacks", PATH_CONFIG)
    );

    //Set tanks
    master->setTankVector(
        helperFunc<softwareConfig::WaterStruct, hardwareConfig::WaterStructure, software::Tank,
            hardware::Water>("waterTanks", PATH_CONFIG)
    );

    return master;
}*/