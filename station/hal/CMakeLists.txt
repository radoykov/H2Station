#HAL library
find_package(Protobuf CONFIG REQUIRED)

#Add proto files for compilation
add_library(HAL STATIC
        telemetry.proto
        controller.proto
        commands.proto
        events.proto
)

# Generates protos
protobuf_generate(TARGET HAL LANGUAGE cpp)

# Linking
target_link_libraries(HAL PUBLIC protobuf::libprotobuf)

#Include shortcut and for generationg proto.pb.h
target_include_directories(HAL PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
)
