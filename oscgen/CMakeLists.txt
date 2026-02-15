cmake_minimum_required(VERSION 3.17)
project(oscgen C)

set(CMAKE_C_STANDARD 99)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/includes)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/libraries)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/sources)

add_executable(oscgen oscgen.c sources/breakpoints.c sources/wave.c)
add_subdirectory(portsf)


#find_library(PORTSF
 #       NAMES PORTSFlib
  #      HINTS "${CMAKE_CURRENT_SOURCE_DIR}/libraries/"
   #     lib)

target_link_libraries(oscgen PUBLIC PORTSF m)
#target_link_libraries(oscgen m)

# add the binary tree to the search path for include files
# so that we will find TutorialConfig.h
target_include_directories(oscgen PUBLIC
        "${PROJECT_BINARY_DIR}"
        "${PROJECT_SOURCE_DIR}/portsf"
        )

target_link_libraries(oscgen PUBLIC ${PORTSF})
