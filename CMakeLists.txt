
cmake_minimum_required(VERSION 3.20)

project(LimitBook LANGUAGES CXX)

# Use C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable CTest
include(CTest)

# Build the C++ matching engine library
add_library(limitbook_engine
    engine/src/order.cpp
    engine/src/orderbook.cpp
)

# Tell the compiler where header files are located
target_include_directories(limitbook_engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/include
)

# Enable compiler warnings
target_compile_options(limitbook_engine PRIVATE
    -Wall -Wextra -Wpedantic
)

# Configure GoogleTest
if(BUILD_TESTING)

    find_package(GTest REQUIRED)

    # Build the test executable
    add_executable(limitbook_tests
        tests/order_test.cpp
        tests/orderbook_test.cpp
    )

    # Link engine and GoogleTest
    target_link_libraries(limitbook_tests
        PRIVATE
            limitbook_engine
            GTest::gtest_main
    )

    # Automatically discover GoogleTests
    include(GoogleTest)
    gtest_discover_tests(limitbook_tests)

endif()
