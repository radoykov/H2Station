cmake_minimum_required(VERSION 4.1)
project(ARH2)

set(CMAKE_CXX_STANDARD 20)
#Creating Hardware as a library
file(GLOB_RECURSE HARDWARE_SOURCES
        hardware/fuel/*.cpp
        hardware/fuel/*.h
)
add_library(Hardware ${HARDWARE_SOURCES})

#Shorter include
target_include_directories(Hardware PUBLIC
        hardware
)
#Main program
add_executable(ARH2
        engine/main.cpp
)
#Dependencies
target_link_libraries(ARH2 PRIVATE Hardware)