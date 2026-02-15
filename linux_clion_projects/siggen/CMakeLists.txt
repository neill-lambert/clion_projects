cmake_minimum_required(VERSION 3.17)
project(siggen C)

set(CMAKE_C_STANDARD 99)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/includes)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/libraries)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/sources)


add_executable(siggen ../siggen2/siggen.c)

find_library(PORTSF
        NAMES PORTSFlib
        HINTS "${CMAKE_CURRENT_SOURCE_DIR}/libraries/"
        lib)

target_link_libraries(siggen PUBLIC ${PORTSF})
