## Hardware simulator unit tests — Google Test via FetchContent

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.15.2
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(HardwareTests
    gasTankTests.cpp
    cellTests.cpp
    coolerTests.cpp
    stackTests.cpp
    controllerTests.cpp
    waterTests.cpp
    ../core/cell.cpp
    ../core/stack.cpp
    ../cooler/cooler.cpp
    ../controller/controller.cpp
    ../fuel/water.cpp
)

target_link_libraries(HardwareTests PRIVATE GTest::gtest_main GasTank MessageQueues)

include(GoogleTest)
gtest_discover_tests(HardwareTests)
