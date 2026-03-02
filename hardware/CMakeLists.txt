##Hardware library
add_library(MessageQueues INTERFACE)
target_sources(MessageQueues INTERFACE messageQueues/telemetry.h)
target_include_directories(MessageQueues INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(MessageQueues INTERFACE HAL external_deps)

add_library(Update STATIC SuperClass/update.cpp SuperClass/update.h)
target_include_directories(Update PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(SuperClass INTERFACE)
target_sources(SuperClass INTERFACE SuperClass/superClass.h)
target_include_directories(SuperClass INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(SuperClass INTERFACE Update)

add_library(JsonRead INTERFACE)
target_sources(JsonRead INTERFACE jsonTools/read.h)
target_include_directories(JsonRead INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

# Helper macro to reduce repetition
function(add_component name path)
    file(GLOB_RECURSE SRC
            "${path}/*.cpp"
            "${path}/*.h"
            "${path}/*.json"
    )
    add_executable(${name} ${SRC})
    target_link_libraries(${name}
            PRIVATE HAL external_deps MessageQueues JsonRead SuperClass
    )
endfunction()

# Components
add_component(Fuel fuel)
add_component(Core core)
add_component(Cooler cooler)
add_component(OutputGasH2 outputGases/h2)
add_component(OutputGasO2 outputGases/o2)
add_component(Compressor compressor)
add_component(Controller controller)