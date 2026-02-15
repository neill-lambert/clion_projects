cmake_minimum_required(VERSION 3.30)
project(WaveformGenerator C)
add_subdirectory(Inc)
add_subdirectory(Src)

set(CMAKE_C_STANDARD 11)


add_executable(WaveformGenerator main.c CommandHandler)

