cmake_minimum_required(VERSION 3.17)
project(player_native)

set(CMAKE_CXX_STANDARD 14)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(includes)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/libraries)


add_executable(player_native main.c)
add_library(TINY STATIC tinyAudioLib.c )
add_library(PORTSF STATIC portsf.c ieee80.c)

add_library(PORTAUDIO UNKNOWN IMPORTED GLOBAL)

set_property(TARGET PORTAUDIO PROPERTY IMPORTED_LOCATION "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug/portaudio_x64.lib")
target_include_directories(PORTAUDIO INTERFACE "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug")
target_link_directories(PORTAUDIO INTERFACE "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug")


#find_library(PORTSF
 #       NAMES PORTSFlib
  #      HINTS "${CMAKE_CURRENT_SOURCE_DIR}/libraries/"
   #     lib)



target_link_libraries(player_native PUBLIC PORTSF)
target_link_libraries(player_native PUBLIC TINY)
target_link_libraries(player_native PUBLIC PORTAUDIO)


#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DREALTIME")