cmake_minimum_required(VERSION 3.16)
project(QTHomeWork)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Add all source files
file(GLOB_RECURSE SOURCE_FILES "*.cpp" "*.h")

add_executable(QTHomeWork ${SOURCE_FILES})

target_link_libraries(QTHomeWork PRIVATE Qt6::Widgets)
