#Hardware library
add_library(MessageQueues messageQueues/Telemetry.cpp messageQueues/Telemetry.h)

add_library(JsonRead INTERFACE)
target_sources(JsonRead INTERFACE jsonTools/read.h)

add_library(Simulation simulation/update.cpp simulation/update.h)

target_include_directories(MessageQueues PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(JsonRead INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(Simulation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

#Fuel
file(GLOB_RECURSE FUEL_SOURCES
        "fuel/*.cpp"
        "fuel/*.h"
        "fuel/*.json"
)
add_executable(Fuel ${FUEL_SOURCES})
target_link_libraries(Fuel PRIVATE HAL external_deps MessageQueues JsonRead Simulation)

#Core
file(GLOB_RECURSE CORE_SOURCES
        "core/*.cpp"
        "core/*.h"
        "core/*.json"
)
add_executable(Core ${CORE_SOURCES})
target_link_libraries(Core PRIVATE HAL external_deps MessageQueues JsonRead Simulation)

#cooler/cooler.cpp
#cooler/cooler.h
#outputGas/h2.cpp
#outputGas/h2.h
#power/powerSupply.cpp
#power/powerSupply.h