cmake_minimum_required(VERSION 3.16) # check the version of CMake

set(PROJECT_NAME tdiff) # CMake adds ".exe" on Windows by itself
project(${PROJECT_NAME} CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(headers
        gen.h
    )

set(sources
        main.cpp
    )

add_executable( ${PROJECT_NAME} ${sources} ${headers} )
