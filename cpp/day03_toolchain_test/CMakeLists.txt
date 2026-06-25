cmake_minimum_required(VERSION 3.20)

project(day03_toolchain_test LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(toolchain_test main.cpp)
