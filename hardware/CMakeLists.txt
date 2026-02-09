#Hardware library
add_library(HardwareLib
        cooler/cooler.cpp
        cooler/cooler.h
        core/cell.cpp
        core/cell.h
        core/stack.cpp
        core/stack.h
        fuel/water.cpp
        fuel/water.h
        fuel/tank1.json
        outputGas/h2.cpp
        outputGas/h2.h
        power/powerSupply.cpp
        power/powerSupply.h
        simulation/update.cpp
        simulation/update.h
)
target_include_directories(HardwareLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

#HardwareLib depend on HAL
target_link_libraries(HardwareLib PUBLIC HAL)

find_package(cppzmq CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
# Standalone hardware executable
add_executable(Simulation1
        fuel/main.cpp
)
add_executable(Simulation2
        core/main.cpp
)

target_link_libraries(Simulation1 PRIVATE nlohmann_json::nlohmann_json cppzmq)
target_link_libraries(Simulation1 PRIVATE HardwareLib)
target_link_libraries(Simulation2 PRIVATE nlohmann_json::nlohmann_json cppzmq)
target_link_libraries(Simulation2 PRIVATE HardwareLib)