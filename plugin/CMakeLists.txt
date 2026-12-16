cmake_minimum_required(VERSION 3.16)
project(KiriQsPlugin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(QT_QML_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/KiriPlugin")

include(cmake/link_qt.cmake)

qt_standard_project_setup(REQUIRES 6.12)

add_subdirectory(src/Kiri)