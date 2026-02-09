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
        outputGas/h2.cpp
        outputGas/h2.h
        power/powerSupply.cpp
        power/powerSupply.h
        simulation/update.cpp
        simulation/update.h
        fuel/tank1.json
)
target_include_directories(HardwareLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

#HardwareLib depend on HAL
target_link_libraries(HardwareLib PUBLIC HAL)

#add_library(HarwareConfig
#        config/read.h
#)
#target_include_directories(HarwareConfig PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
#target_link_libraries(HarwareConfig PUBLIC HAL EngineLib)

# Standalone hardware executable
add_executable(Symulation
        fuel/main.cpp
)

target_link_libraries(Symulation PRIVATE HardwareLib)