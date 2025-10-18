cmake_minimum_required(VERSION 3.16)
project(VirtualHilGUI VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Qt features
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Source directory
set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")

# Find required Qt modules
find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

# Explicitly define UI file(s)
set(UI_FILES
    ${SRC_DIR}/MainWindow.ui
)

set(SOURCES
    ${SRC_DIR}/main.cpp
    ${SRC_DIR}/MainWindow.cpp
    ${UI_FILES}
)

set(HEADERS
    ${SRC_DIR}/MainWindow.h
)

# Define executable
qt_add_executable(virtual_hil_gui
    ${SOURCES}
    ${HEADERS}
)

# Link Qt libraries
target_link_libraries(virtual_hil_gui PRIVATE
    Qt6::Widgets
    Qt6::Network
)

# Include directories
target_include_directories(virtual_hil_gui PRIVATE ${SRC_DIR})

# Output directory
set_target_properties(virtual_hil_gui PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
