cmake_minimum_required(VERSION 4.4)
project(RYU_8)

set(CMAKE_CXX_STANDARD 20)

add_executable(RYU_8 main.cpp
        cpu.hpp
        cpu.cpp
        alu.hpp
        alu.cpp
        cpu_test.cpp
        cpu_test.cpp
        instruction.hpp)
