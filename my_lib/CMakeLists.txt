cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(AttendanceLibrary VERSION 1.0.0 LANGUAGES CXX)

add_library(AttendanceLibrary STATIC student.cpp lesson.cpp lesson_group.cpp attendance_record.cpp 
attendance_manager.cpp 
report_generator.cpp
file_attendance_repository.cpp)

target_include_directories(AttendanceLibrary PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
