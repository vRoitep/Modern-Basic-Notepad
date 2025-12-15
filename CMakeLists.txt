cmake_minimum_required(VERSION 3.16)
project(ModernNotepad)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Qt MOC (Meta-Object Compiler)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Try Qt6 first, then fall back to Qt5
find_package(Qt6 COMPONENTS Widgets QUIET)
if(Qt6_FOUND)
    message(STATUS "Found Qt6")
    add_executable(ModernNotepad ModernNotepad.cpp)
    target_link_libraries(ModernNotepad Qt6::Widgets)
else()
    find_package(Qt5 COMPONENTS Widgets REQUIRED)
    message(STATUS "Found Qt5")
    add_executable(ModernNotepad ModernNotepad.cpp)
    target_link_libraries(ModernNotepad Qt5::Widgets)
endif()

# Platform-specific settings
if(WIN32)
    set_target_properties(ModernNotepad PROPERTIES WIN32_EXECUTABLE TRUE)
endif()