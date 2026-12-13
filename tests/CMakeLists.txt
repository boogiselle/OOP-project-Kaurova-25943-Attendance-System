cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(AttendanceTests VERSION 0.0.0 LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(AttendanceTests tests.cpp)

target_link_libraries(AttendanceTests PRIVATE GTest::gtest_main)
target_link_libraries(AttendanceTests PRIVATE AttendanceLibrary)

include(GoogleTest)
gtest_discover_tests(AttendanceTests)