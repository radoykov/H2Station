## Engine

# Exceptions
add_library(Exceptions INTERFACE)
target_include_directories(Exceptions INTERFACE .)

# SoftwareConfig
add_library(Configs INTERFACE)
target_include_directories(Configs INTERFACE .)

# JSON config reader
add_library(ReadConfigs INTERFACE)
target_include_directories(ReadConfigs INTERFACE .)
target_link_libraries(ReadConfigs INTERFACE Configs)

# Ports (pure virtual interfaces)
add_library(Ports INTERFACE)
target_include_directories(Ports INTERFACE .)
target_link_libraries(Ports INTERFACE Configs HAL)

# Adapters (ZMQ implementations of ports)
add_library(Adapters STATIC
        adapters/metrics/metrics.cpp adapters/metrics/metrics.h
        adapters/actions/actions.cpp adapters/actions/actions.h
)
target_include_directories(Adapters PUBLIC .)
target_link_libraries(Adapters PUBLIC Ports external_deps)

# Cloud adapter (Paho MQTT implementation of ICloudComm) — compiled target
find_package(PahoMqttCpp CONFIG REQUIRED)
add_library(CloudComm STATIC
        adapters/cloudComm/cloudComm.cpp
        adapters/cloudComm/cloudComm.h
)
target_include_directories(CloudComm PUBLIC .)
target_link_libraries(CloudComm PUBLIC
        Ports HAL external_deps
        PahoMqttCpp::paho-mqttpp3-static
)

# Store (owns ports, translates proto <-> domain structs)
add_library(Store
        store/metrics_store.cpp
        store/metrics_store.h
        store/filter.h
)
target_include_directories(Store PUBLIC .)
target_link_libraries(Store PUBLIC Ports Configs external_deps)

# Device classes (depend only on Store)
add_library(Classes
        classes/stack/stack.cpp classes/stack/stack.h
        classes/water/water.cpp classes/water/water.h
        classes/h2/h2.cpp classes/h2/h2.h
        classes/o2/o2.cpp classes/o2/o2.h
        classes/cooler/cooler.cpp classes/cooler/cooler.h
        classes/station/station.cpp classes/station/station.h
)
target_include_directories(Classes PUBLIC .)
target_link_libraries(Classes PUBLIC Store Configs)

# Paths interface
add_library(ConfigPaths INTERFACE)
target_compile_definitions(ConfigPaths INTERFACE
        PATH_STACK_CONFIG="${CMAKE_SOURCE_DIR}/station/engine/classes/stack/config"
        PATH_WATER_CONFIG="${CMAKE_SOURCE_DIR}/station/engine/classes/water/config"
        PATH_COOLER_CONFIG="${CMAKE_SOURCE_DIR}/station/engine/classes/cooler/config"
        PATH_H2_CONFIG="${CMAKE_SOURCE_DIR}/station/engine/classes/h2/config"
        PATH_O2_CONFIG="${CMAKE_SOURCE_DIR}/station/engine/classes/o2/config"
)

# Station factory
add_library(CreateStation
        createStation/createStation.cpp
        createStation/createStation.h
)
target_include_directories(CreateStation PUBLIC .)
target_link_libraries(CreateStation PRIVATE Classes Store Adapters Configs HAL ConfigPaths)

# Core logic
add_library(EngineLogic
        core/engineCore.cpp core/engineCore.h
        core/safetyMonitor.cpp core/safetyMonitor.h
)
target_include_directories(EngineLogic PUBLIC .)
target_link_libraries(EngineLogic PRIVATE Classes Store Ports HAL)

# EngineApp
add_executable(EngineApp main.cpp)
target_link_libraries(EngineApp PRIVATE
        EngineLogic
        CreateStation
        Adapters
        CloudComm
        external_deps
        HAL
)
