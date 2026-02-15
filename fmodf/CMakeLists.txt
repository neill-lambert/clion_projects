cmake_minimum_required(VERSION 3.28)
project(fmodf)

set(CMAKE_CXX_STANDARD 17)

add_executable(fmodf main.c)
target_link_libraries(fmodf m)
