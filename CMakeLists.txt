cmake_minimum_required(VERSION 3.14)

project(AttendanceSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_subdirectory(my_lib)

add_executable(AttendanceSystem
    src/main.cpp
)

target_link_libraries(AttendanceSystem PRIVATE AttendanceLibrary)

add_subdirectory(tests)

add_subdirectory(GUI/AttendanceGUI)