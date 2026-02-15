cmake_minimum_required(VERSION 3.27)
project(object_pattern C)

set(CMAKE_C_STANDARD 11)

add_executable(object_pattern main.c
        main.h
        my_object.h
        my_object.c)
