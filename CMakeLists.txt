cmake_minimum_required(VERSION 4.1)
project(H2Station)

set(CMAKE_CXX_STANDARD 20)

add_library(Sensors
        hardware/electrolyzer/sensors/fuel/water.c
        hardware/electrolyzer/sensors/cooling/cooling.c
        hardware/electrolyzer/sensors/core/cell.c
        hardware/electrolyzer/sensors/outputGas/h2.c
        hardware/electrolyzer/sensors/power/powerSupply.c
)

target_include_directories(Sensors
        PRIVATE
        hardware/electrolyzer/sensors/fuel
)

add_library(HAL
        hardware/electrolyzer/hal/hal.c
)

target_include_directories(HAL
        PUBLIC
        hardware/electrolyzer/hal
        PRIVATE
        hardware/electrolyzer/sensors/fuel
)

# HAL uses Sensors internally only
target_link_libraries(HAL PRIVATE Sensors)

add_executable(H2Station engine/main.cpp)

target_link_libraries(H2Station PRIVATE HAL)

# Language standards
set_target_properties(H2Station PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED YES
)

set_target_properties(HAL PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED YES
)

set_target_properties(Sensors PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED YES
)