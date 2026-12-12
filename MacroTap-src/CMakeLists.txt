cmake_minimum_required(VERSION 3.21)
project(MacroTap VERSION 1.0.0)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
    src/MacroTap.cpp
    src/XDBotBridge.cpp
)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Set GEODE_SDK to your Geode SDK directory")
endif()
add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME})
