#Hardware library
add_library(MessageQueues messageQueues/Telemetry.cpp messageQueues/Telemetry.h)

add_library(JsonRead INTERFACE)
target_sources(JsonRead INTERFACE jsonTools/read.h)

add_library(Simulation simulation/update.cpp simulation/update.h)

target_include_directories(MessageQueues PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(JsonRead INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(Simulation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}                                                                 )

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

#Cooler
file(GLOB_RECURSE COOLER_SOURCES
        "cooler/*.cpp"
        "cooler/*.h"
        "cooler/*.json"
)
add_executable(Cooler ${COOLER_SOURCES})
target_link_libraries(Cooler PRIVATE HAL external_deps MessageQueues JsonRead Simulation)

#Output gases
#Hydrogen
file(GLOB_RECURSE OUTPUT_GAS_H2_SOURCES
        "outputGases/h2/*.cpp"
        "outputGases/h2/*.h"
        "outputGases/h2/*.json"
)
add_executable(OutputGasH2 ${OUTPUT_GAS_H2_SOURCES})
target_link_libraries(OutputGasH2 PRIVATE HAL external_deps MessageQueues JsonRead Simulation)

#Oxygen
file(GLOB_RECURSE OUTPUT_GAS_O2_SOURCES
        "outputGases/o2/*.cpp"
        "outputGases/o2/*.h"
        "outputGases/o2/*.json"
)
add_executable(OutputGasO2 ${OUTPUT_GAS_O2_SOURCES})
target_link_libraries(OutputGasO2 PRIVATE HAL external_deps MessageQueues JsonRead Simulation)

#Compressor
file(GLOB_RECURSE COMPRESSOR_SOURCES
        "compressor/*.cpp"
        "compressor/*.h"
        "compressor/*.json"
)
add_executable(Compressor ${COMPRESSOR_SOURCES})
target_link_libraries(Compressor PRIVATE HAL external_deps MessageQueues JsonRead Simulation)

#Power
file(GLOB_RECURSE POWER_SOURCES
        "power/*.cpp"
        "power/*.h"
        "power/*.json"
)
add_executable(Power ${POWER_SOURCES})
target_link_libraries(Power PRIVATE HAL external_deps MessageQueues JsonRead Simulation)