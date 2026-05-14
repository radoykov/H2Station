## Engine

# Exceptions
add_library(Exceptions INTERFACE)
target_include_directories(Exceptions INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

# SoftwareConfig
add_library(Configs INTERFACE)
target_include_directories(Configs INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

# JSON config reader
add_library(ReadConfigs INTERFACE)
target_include_directories(ReadConfigs INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ReadConfigs INTERFACE Configs)

# ZMQ communications
add_library(Communication INTERFACE)
target_include_directories(Communication INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Communication INTERFACE external_deps HAL)

# Ports
add_library(Ports INTERFACE)
target_include_directories(Ports INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Ports INTERFACE Configs HAL)

# Adapters
add_library(Adapters INTERFACE)
target_include_directories(Adapters INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Adapters INTERFACE Ports Communication external_deps)

# Device classes
add_library(Classes
        classes/stack/stack.cpp classes/stack/stack.h
        classes/water/tank.cpp classes/water/tank.h
        classes/h2/h2.cpp classes/h2/h2.h
        classes/o2/o2.cpp classes/o2/o2.h
        classes/cooler/cooler.cpp classes/cooler/cooler.h
        classes/station/station.cpp classes/station/station.h
)
target_include_directories(Classes PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Classes PRIVATE Configs Communication external_deps)

# Station factory
add_library(CreateStation
        createStation/createStation.cpp
        createStation/createStation.h
)
target_include_directories(CreateStation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(CreateStation PRIVATE Classes Configs Communication external_deps HAL)

# Core logic
add_library(EngineLogic
        core/watchdogCore.cpp core/watchdogCore.h
        core/engineCore.cpp core/engineCore.h
)
target_include_directories(EngineLogic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(EngineLogic PRIVATE Ports Classes)

# EngineApp
add_executable(EngineApp main.cpp)
target_link_libraries(EngineApp PRIVATE
        EngineLogic
        Classes
        CreateStation
        Adapters
        Communication
        external_deps
        HAL
)
target_compile_definitions(EngineApp PRIVATE
        PATH_CONFIG="${CMAKE_SOURCE_DIR}/engine/config/station.json"
)