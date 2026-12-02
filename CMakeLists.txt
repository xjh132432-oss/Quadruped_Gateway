cmake_minimum_required(VERSION 3.20)

project(
    Quadruped_Gateway
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest REQUIRED)
endif()

add_executable(
    binary_basics
    examples/binary_basics.cpp
)

add_executable(
    memory_layout
    examples/memory_layout.cpp)

add_executable(
    float_encoding
    examples/float_encoding.cpp
)
