#Engine
add_library(EngineLib
        initialSetup/readConfigs/read.cpp
        initialSetup/readConfigs/read.h
        classes/stack/stack.cpp
        classes/stack/stack.h
        classes/fuel/Tank.cpp
        classes/fuel/Tank.h
        classes/station/station.cpp
        classes/station/station.h
)

target_include_directories(EngineLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(EngineLib PUBLIC HAL PRIVATE HarwareConfig)

# Only this have access to hardware classes
add_executable(EngineApp
        main.cpp
        initialSetup/createStation/createStation.cpp
        initialSetup/createStation/createStation.h
)
#Dependens on both
target_link_libraries(EngineApp PRIVATE EngineLib HardwareLib)


#Config path
target_compile_definitions(EngineLib PRIVATE
        PATH_CONFIG_STACK="${CMAKE_SOURCE_DIR}/engine/config/stack/stack.json"
)