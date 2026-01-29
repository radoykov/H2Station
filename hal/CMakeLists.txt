#HAL library
add_library(HAL INTERFACE)

#Include shortcut
target_include_directories(HAL INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})