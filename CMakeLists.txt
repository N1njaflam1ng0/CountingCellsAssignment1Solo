cmake_minimum_required(VERSION 4.0)
project(CountingCells C)

set(CMAKE_C_STANDARD 11)

include_directories(code_and_samples)

add_executable(CountingCells
        code_and_samples/cbmp.c
        code_and_samples/cbmp.h
        code_and_samples/main.c)
