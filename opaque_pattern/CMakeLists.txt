cmake_minimum_required(VERSION 3.27)
project(opaque_pattern C)

set(CMAKE_C_STANDARD 11)

add_executable(opaque_pattern main.c
        opaque.h
        opaque.c)
