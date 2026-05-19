cmake_minimum_required(VERSION 4.1)
project(ARH2)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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
add_subdirectory(cloud)