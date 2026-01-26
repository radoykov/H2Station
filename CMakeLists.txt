cmake_minimum_required(VERSION 4.1)
project(ARH2)

set(CMAKE_CXX_STANDARD 20)
#Creating Hardware as a library
add_library(Hardware
        hardware/cooler/cooler.cpp
        hardware/cooler/cooler.h
        hardware/core/cell.cpp
        hardware/core/cell.h
        hardware/fuel/water.cpp
        hardware/fuel/water.h
        hardware/outputGas/h2.cpp
        hardware/outputGas/h2.h
        hardware/power/powerSupply.cpp
        hardware/power/powerSupply.h
        engine/config/safety/config.h

        hal/icore.h
#        hardware/main/main.cpp
#        hardware/main/main.h
)

#Shorter include
target_include_directories(Hardware PUBLIC
        hardware
)
#Main program
add_executable(ARH2
        engine/main.cpp
#        engine/plugins/core/cell.cpp
#        engine/plugins/core/cell.h
)
#Dependencies
target_link_libraries(ARH2 PRIVATE Hardware)