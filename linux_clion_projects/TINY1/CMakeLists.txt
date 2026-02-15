cmake_minimum_required(VERSION 3.17)
project(TINY1)

set(CMAKE_CXX_STANDARD 14)


include_directories(${CMAKE_CURRENT_SOURCE_DIR})
add_library(PORTAUDIO UNKNOWN IMPORTED GLOBAL)
set_property(TARGET PORTAUDIO PROPERTY IMPORTED_LOCATION "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug/portaudio.dll")
#C:\Users\neill\Documents\portaudio\build\msvc\WWME\64
target_include_directories(PORTAUDIO INTERFACE "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug/")
target_link_directories(PORTAUDIO INTERFACE "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug/")


add_executable(TINY1 main.cpp)

add_library(TINY STATIC tinyAudioLib.c)
#find_library(PORTAUDIO portaudio.dll HINTS${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(TINY1 PUBLIC PORTAUDIO)
target_link_libraries(TINY1 PUBLIC TINY)

