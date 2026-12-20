## Simulated hardware: one process per module plus the controller that links them

set(HARDWARE_DIR ${CMAKE_CURRENT_SOURCE_DIR})

add_library(JsonTools INTERFACE)
target_sources(JsonTools INTERFACE jsonTools/readConfig.h)
target_include_directories(JsonTools INTERFACE .)
target_link_libraries(JsonTools INTERFACE external_deps)

add_library(Timer timer/timer.h timer/timer.cpp)
target_include_directories(Timer PUBLIC .)
target_link_libraries(Timer PUBLIC JsonTools)
target_compile_definitions(Timer PRIVATE CONFIG_DIR="${HARDWARE_DIR}/timer/")

add_library(Scheduler scheduler/scheduler.cpp scheduler/scheduler.h)
target_include_directories(Scheduler PUBLIC .)

add_library(Terminal
        terminal/terminalInput.cpp
        terminal/terminalInput.h
        terminal/terminalMenu.cpp
        terminal/terminalMenu.h
)
target_include_directories(Terminal PUBLIC .)

add_library(MessageQueues INTERFACE)
target_sources(MessageQueues INTERFACE
        messageQueues/commands.h
        messageQueues/endpoint.h
        messageQueues/synchronizer.h
        messageQueues/telemetry.h
)
target_include_directories(MessageQueues INTERFACE .)
target_link_libraries(MessageQueues INTERFACE HAL external_deps Timer)

# Base class of the modules and the shared process entry point
add_library(HardwareModule INTERFACE)
target_sources(HardwareModule INTERFACE module/hardwareModule.h module/iUpdatable.h module/moduleRunner.h)
target_include_directories(HardwareModule INTERFACE .)
target_link_libraries(HardwareModule INTERFACE MessageQueues Scheduler Terminal Timer JsonTools)

# Hydrogen and oxygen tanks share one implementation
add_library(GasTank STATIC
        outputGases/gasTank.cpp
        outputGases/gasTank.h
        outputGases/gasTankApp.h
        outputGases/gasTraits.h
        outputGases/config/gasTankConfig.h
)
target_link_libraries(GasTank PUBLIC HardwareModule)

# One executable per module; configs are read from <module dir>/config/
function(add_hardware_process name dir)
    file(GLOB_RECURSE sources CONFIGURE_DEPENDS "${dir}/*.cpp" "${dir}/*.h")
    add_executable(${name} ${sources})
    target_link_libraries(${name} PRIVATE HardwareModule ${ARGN})
    target_compile_definitions(${name} PRIVATE CONFIG_DIR="${HARDWARE_DIR}/${dir}/config/")
endfunction()

add_hardware_process(fuel fuel)
add_hardware_process(core core)
add_hardware_process(cooler cooler)
add_hardware_process(outputGasH2 outputGases/h2 GasTank)
add_hardware_process(outputGasO2 outputGases/o2 GasTank)
add_hardware_process(controller controller)

if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
