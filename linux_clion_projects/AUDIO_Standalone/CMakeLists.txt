set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)
set(CMAKE_SYSTEM_VERSION 1)
cmake_minimum_required(VERSION 3.17)

# specify cross compilers and tools
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)
set(CMAKE_ASM_COMPILER  arm-none-eabi-gcc)
set(CMAKE_AR arm-none-eabi-ar)
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
set(CMAKE_OBJDUMP arm-none-eabi-objdump)
set(SIZE arm-none-eabi-size)

# project settings
project(AUDIO_Standalone C CXX ASM)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)

cmake_minimum_required(VERSION 3.17)

set(TOOLCHAIN_BIN_DIR ${TOOLCHAIN_PREFIX}/bin)
set(TOOLCHAIN_INC_DIR ${TOOLCHAIN_PREFIX}/${TOOLCHAIN}/include)
set(TOOLCHAIN_LIB_DIR ${TOOLCHAIN_PREFIX}/${TOOLCHAIN}/lib)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/SW4STM32/STM32746G-DISCOVERY_USBD-FS/STM32F746NGHX_FLASH.ld)

add_definitions(-DSTM32F746xx)

file(GLOB_RECURSE USER_SOURCES "Src/*.c")
file(GLOB_RECURSE HAL_SOURCES "Drivers/STM32F7xx_HAL_Driver/Src/*.c")
file(GLOB_RECURSE SOURCES  "Src/*.*" "Middlewares/*.*" "Drivers/*.*")
file(GLOB_RECURSE BSP_SOURCES "Drivers/BSP/STM32746G-Discovery/*.c")

include_directories(Inc)
include_directories(Drivers/STM32F7xx_HAL_Driver/Inc)
include_directories(Drivers/CMSIS/Include)
include_directories(Drivers/CMSIS/Device/ST/STM32F7xx/Include)
include_directories(Drivers/CMSIS/Device/ST/STM32F7xx/Include)
include_directories(Middlewares/ST/STM32_USB_Device_Library/Core/Inc)
include_directories(Middlewares/ST/STM32_USB_Device_Library/Class/AUDIO/Inc)
include_directories(Drivers/BSP/STM32746G-Discovery)

#include_directories(Drivers/STM32F7xx_HAL_Driver/Inc/)
#include_directories(Drivers/STM32F7xx_HAL_Driver/Src/)
#include_directories(Drivers/STM32F7xx_HAL_Driver/Inc/)

add_library(CMSIS
        Src/system_stm32f7xx.c
        SW4STM32/startup_stm32f746xx.s
        )
#[[add_library(HAL
        Src/system_stm32f7xx.c
        Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal.c
        SW4STM32/startup_stm32f746xx.s
        )
add_library(BSP
        Src/system_stm32f7xx.c
        Drivers/BSP/STM32746G-Discovery/stm32746g_discovery.c
        SW4STM32/startup_stm32f746xx.s
        )]]

add_compile_definitions(USE_HAL_DRIVER
        USE_BSP_DRIVER
        USE_STM32746G_DISCO
        USE_USB_FS
        USE_IOEXPANDER)

set(CMAKE_EXE_LINKER_FLAGS "-Wall  -mthumb -mabi=aapcs ")

add_compile_options(-mcpu=cortex-m7 -mthumb  -std=gnu11 -g3 -DUSE_HAL_DRIVER -DSTM32F746xx -DUSE_STM32746G_DISCO -DUSE_USB_FS -DUSE_IOEXPANDER)
add_compile_options( -Wl,-Map=output.map -specs=nano.specs)
add_compile_options(-Os -ffunction-sections -Wall -fstack-usage  -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb)

add_link_options(-mcpu=cortex-m7  -static --specs=nano.specs  --specs=nosys.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard   -lc -lm  -flto)

if ("${CMAKE_BUILD_TYPE}" STREQUAL "Release")
    message(STATUS "Maximum optimization for speed")
    add_compile_options(-Ofast)
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "RelWithDebInfo")
    message(STATUS "Maximum optimization for speed, debug info included")
    add_compile_options(-Ofast -g)
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "MinSizeRel")
    message(STATUS "Maximum optimization for size")
    add_compile_options(-Os)
else ()
    message(STATUS "Minimal optimization, debug info included")
    add_compile_options(-Og -g)
endif ()

add_executable(${PROJECT_NAME}.elf ${SOURCES} ${USER_SOURCES} ${HAL_SOURCES} ${BSP_SOURCES} ${LINKER_SCRIPT})

target_link_libraries(${PROJECT_NAME}.elf CMSIS BSP HAL)

set(HEX_FILE ${PROJECT_SOURCE_DIR}/build/${PROJECT_NAME}.hex)
set(BIN_FILE ${PROJECT_SOURCE_DIR}/build/${PROJECT_NAME}.bin)
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -Oihex $ ${HEX_FILE}
        COMMAND ${CMAKE_OBJCOPY} -Obinary $ ${BIN_FILE}
        COMMENT "Building ${HEX_FILE} \nBuilding ${BIN_FILE}")


