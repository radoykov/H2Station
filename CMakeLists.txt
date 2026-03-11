cmake_minimum_required(VERSION 4.1)
project(ARH2)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Load external libraries
find_package(cppzmq CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(protobuf CONFIG REQUIRED)
find_package(absl CONFIG REQUIRED)

#Create interface for them
add_library(external_deps INTERFACE)

target_link_libraries(external_deps INTERFACE
        nlohmann_json::nlohmann_json
        cppzmq
        ${Protobuf_LIBRARIES}
        absl::abseil_dll
)

add_subdirectory(hal)
add_subdirectory(hardware)
add_subdirectory(engine)
