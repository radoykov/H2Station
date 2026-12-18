cmake_minimum_required(VERSION 4.1)
project(ARH2 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # for clangd / clang-tidy

# Station unit tests (GoogleTest, hardware + engine). enable_testing() has to run in the top-level
# directory, otherwise `ctest --test-dir <build>` finds no tests.
option(BUILD_TESTS "Build the station unit tests (hardware + engine)" ON)
if(BUILD_TESTS)
    enable_testing()
endif()

find_package(cppzmq CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(protobuf CONFIG REQUIRED)

add_library(external_deps INTERFACE)

target_link_libraries(external_deps INTERFACE
        nlohmann_json::nlohmann_json
        cppzmq
        protobuf::libprotobuf
)

add_subdirectory(station/hal)
add_subdirectory(station/hardware)
add_subdirectory(station/engine)
