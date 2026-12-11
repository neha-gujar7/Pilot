
cmake_minimum_required(VERSION 3.16)

project(EdgePilot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_executable(edgepilot
    src/main.cpp
)

target_link_libraries(edgepilot PRIVATE Threads::Threads)

target_compile_options(edgepilot PRIVATE
    -Wall
    -Wextra
)

message(STATUS "EdgePilot C++17 configuration ready!")
