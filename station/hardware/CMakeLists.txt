##Hardware library

add_library(Scheduler scheduler/scheduler.cpp scheduler/scheduler.h)
target_include_directories(Scheduler PUBLIC .)

add_library(SuperClass INTERFACE)
target_sources(SuperClass INTERFACE superClass/superClass.h superClass/update.h)
target_include_directories(SuperClass INTERFACE .)

add_library(JsonRead INTERFACE)
target_sources(JsonRead INTERFACE jsonTools/read.h)
target_include_directories(JsonRead INTERFACE .)

add_library(Timer timer/timer.h timer/timer.cpp)
target_include_directories(Timer PUBLIC .)
target_link_libraries(Timer PRIVATE JsonRead external_deps)
configure_file(timer/timer.json ${CMAKE_CURRENT_BINARY_DIR}/timer.json COPYONLY)

add_library(MessageQueues INTERFACE)
target_sources(MessageQueues INTERFACE messageQueues/telemetry.h)
target_include_directories(MessageQueues INTERFACE .)
target_link_libraries(MessageQueues INTERFACE HAL external_deps Timer)

# Helper macro to reduce repetition
function(add_component name path)
    file(GLOB_RECURSE SRC
            "${path}/*.cpp"
            "${path}/*.h"
            "${path}/*.json"
    )
    add_executable(${name} ${SRC})
    target_link_libraries(${name}
            PRIVATE HAL external_deps MessageQueues JsonRead SuperClass Scheduler Timer
    )
endfunction()

# Components
add_component(fuel fuel)
add_component(core core)
add_component(cooler cooler)
add_component(outputGasH2 outputGases/h2)
add_component(outputGasO2 outputGases/o2)
add_component(controller controller)

target_compile_definitions(fuel PRIVATE
        CONFIG_DIR="${CMAKE_SOURCE_DIR}/station/hardware/fuel/config/")
target_compile_definitions(core PRIVATE
        CONFIG_DIR="${CMAKE_SOURCE_DIR}/station/hardware/core/config/")
target_compile_definitions(cooler PRIVATE
        CONFIG_DIR="${CMAKE_SOURCE_DIR}/station/hardware/cooler/config/")
target_compile_definitions(outputGasH2 PRIVATE
        CONFIG_DIR="${CMAKE_SOURCE_DIR}/station/hardware/outputGases/h2/config/")
target_compile_definitions(outputGasO2 PRIVATE
        CONFIG_DIR="${CMAKE_SOURCE_DIR}/station/hardware/outputGases/o2/config/")
target_compile_definitions(controller PRIVATE
        CONFIG_DIR="${CMAKE_SOURCE_DIR}/station/hardware/controller/config/")

target_compile_definitions(Timer PRIVATE
        CONFIG_DIR="${CMAKE_SOURCE_DIR}/station/hardware/timer/")