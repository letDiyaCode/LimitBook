
cmake_minimum_required(VERSION 3.20)

project(LimitBook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_library(limitbook_engine
    engine/src/order.cpp
    engine/src/orderbook.cpp
    engine/src/matchingEngine.cpp
)

target_include_directories(limitbook_engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/include
)

target_compile_options(limitbook_engine PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

if(BUILD_TESTING)

    find_package(GTest REQUIRED)

    add_executable(limitbook_tests
        tests/order_test.cpp
        tests/orderbook_test.cpp
        tests/matchingEngine_test.cpp
    )

    target_link_libraries(limitbook_tests
        PRIVATE
            limitbook_engine
            GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(limitbook_tests)

endif()
