cmake_minimum_required(VERSION 3.17)
project(hellotable_native)

set(CMAKE_CXX_STANDARD 14)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(includes)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/libraries)


add_executable(hellotable_native main.cpp)
add_library(TINY STATIC tinyAudioLib.c )


add_library(PORTAUDIO UNKNOWN IMPORTED GLOBAL)

set_property(TARGET PORTAUDIO PROPERTY IMPORTED_LOCATION "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug/portaudio_x64.lib")
target_include_directories(PORTAUDIO INTERFACE "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug")
target_link_directories(PORTAUDIO INTERFACE "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug")


find_library(PORTSF
        NAMES PORTSFlib
        HINTS "${CMAKE_CURRENT_SOURCE_DIR}/libraries/"
        lib)



target_link_libraries(hellotable_native PUBLIC ${PORTSF})
target_link_libraries(hellotable_native PUBLIC TINY)
target_link_libraries(hellotable_native PUBLIC PORTAUDIO)


set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DREALTIME")