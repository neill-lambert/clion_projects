cmake_minimum_required(VERSION 3.31)

project(circular_buffer_3 C)

set(CMAKE_C_STANDARD 11)

set(SOURCE_FILES main.c circbuf.h)

add_executable(circular_buffer_3 ${SOURCE_FILES})

add_library(circ SHARED circbuf.c circbuf.h)
target_link_libraries(circular_buffer_3 circ)