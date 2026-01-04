set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

cmake_minimum_required(VERSION 3.25)
project(H2StationCoreProject LANGUAGES C CXX)

add_library(Sensors
        hardware/electrolyzer/sensors/fuel/water.c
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

add_executable(MyProgram engine/main.cpp)

target_link_libraries(MyProgram PRIVATE HAL)

# Language standards
set_target_properties(MyProgram PROPERTIES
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