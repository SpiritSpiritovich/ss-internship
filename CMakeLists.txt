cmake_minimum_required(VERSION 3.28)
project(task1 C)

set(CMAKE_C_STANDARD 11)

add_executable(task1 main.c
        FunctionList.h)

add_executable(tests tests.c)
