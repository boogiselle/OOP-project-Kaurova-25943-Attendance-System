cmake_minimum_required(VERSION 3.19)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(AttendanceGUI
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(AttendanceGUI
    PRIVATE
        Qt::Core
        Qt::Widgets
        AttendanceLibrary
)

target_compile_definitions(AttendanceGUI
    PRIVATE
        ATTENDANCE_DATA_FILE="${CMAKE_SOURCE_DIR}/attendance_data.txt"
        ATTENDANCE_DEMO_FILE="${CMAKE_SOURCE_DIR}/attendance_demo.txt"
)