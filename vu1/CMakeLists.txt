cmake_minimum_required(VERSION 3.17)
project(vu1)

set(CMAKE_CXX_STANDARD 14)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})


add_executable(vu1 main.cpp vumeterdsp.cc)