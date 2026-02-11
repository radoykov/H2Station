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
        fuel/config/tank1.json
        outputGas/h2.cpp
        outputGas/h2.h
        power/powerSupply.cpp
        power/powerSupply.h
        simulation/update.cpp
        simulation/update.h
)
target_include_directories(HardwareLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

#HardwareLib depend on HAL
target_link_libraries(HardwareLib PUBLIC HAL)

#External libraries
find_package(cppzmq CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(protobuf CONFIG REQUIRED)
find_package(absl CONFIG REQUIRED)

# Standalone hardware executable
add_executable(Simulation1
        fuel/main.cpp
)
add_executable(Simulation2
        core/main.cpp
)

target_link_libraries(Simulation1 PRIVATE nlohmann_json::nlohmann_json cppzmq HardwareLib ${Protobuf_LIBRARIES}  absl::abseil_dll)
#Add proto
target_sources(Simulation1 PRIVATE ${PROTO_SRCS})

target_link_libraries(Simulation2 PRIVATE nlohmann_json::nlohmann_json cppzmq HardwareLib ${Protobuf_LIBRARIES}  absl::abseil_dll)
#Add proto
target_sources(Simulation2 PRIVATE ${PROTO_SRCS})