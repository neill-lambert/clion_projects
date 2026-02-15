cmake_minimum_required(VERSION 3.17)
project(portsf)

set(CMAKE_CXX_STANDARD 14)
set(GCC_COVERAGE_COMPILE_FLAGS "-mcmodel=medium")

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/head)
add_subdirectory(libs)
add_subdirectory(sources)

add_library(PORTSFlib STATIC sources/ieee80.c sources/portsf.c)
target_include_directories(PORTSFlib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR/sources})
target_include_directories(PORTSFlib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR/head})

add_library(PORTAUDIO UNKNOWN IMPORTED GLOBAL)
set_property(TARGET PORTAUDIO PROPERTY IMPORTED_LOCATION "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug/portaudio_x64.lib")

target_include_directories(PORTAUDIO INTERFACE "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug")
target_link_directories(PORTAUDIO INTERFACE "C:/Users/neill/Documents/portaudio/build/msvc/x64/Debug")

target_include_directories(PORTAUDIO INTERFACE ${CMAKE_CURRENT_SOURCE_DIR/libs})

add_library(TINYlib STATIC sources/tinyAudioLib.c)
target_include_directories(TINYlib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR/sources})
target_include_directories(TINYlib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR/head})

add_executable(portsf main.cpp)
target_include_directories(portsf PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(portsf PUBLIC ${CMAKE_CURRENT_SOURCE_DIR/head})
target_include_directories(portsf PUBLIC ${CMAKE_CURRENT_SOURCE_DIR/libs})

target_link_libraries(portsf PUBLIC PORTSFlib)
target_link_libraries(portsf PUBLIC TINYlib)
target_link_libraries(portsf PUBLIC PORTAUDIO)