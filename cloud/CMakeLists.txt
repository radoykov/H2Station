find_package(rabbitmq-c CONFIG REQUIRED)

add_executable(h2_engine main.cpp)

target_include_directories(h2_engine PRIVATE
        ${CMAKE_SOURCE_DIR}/vcpkg/installed/x64-windows-static-md/include
)

target_link_libraries(h2_engine PRIVATE rabbitmq::rabbitmq-static)