cmake_minimum_required(VERSION 4.2.1)
project(H2StationCoreProject)

#set(CMAKE_C_STANDARD 11)
#set(CMAKE_CXX_STANDARD 17)

add_executable(MyProgram)

target_sources(MyProgram
        PRIVATE
        engine/main.cpp
        hardware/electrolyzer/hal/hal.c
        hardware/electrolyzer/sensors/fuel/water.c
)


#to strat the program
#g++ engine/main.cpp hardware/electrolyzer/sensors/fuel/water.c hardware/electrolyzer/hal/hal.c -o H2StationCore.exe
#./H2StationCore.exe