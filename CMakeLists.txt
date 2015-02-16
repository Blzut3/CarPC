cmake_minimum_required(VERSION 2.8)

find_package(Qt4 REQUIRED)
include(${QT_USE_FILE})

set(PostgresSQL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
set(DISPLAYDRIVER_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/DisplayDriver)

set(CMAKE_AUTOMOC TRUE)

add_subdirectory(DisplayDriver)
add_subdirectory(src)
