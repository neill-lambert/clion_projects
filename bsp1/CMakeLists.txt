#[[Here is quick summary:

Initialize project
Enable C and ASM and require to use C99 standard
Create a variable with the list of generated source files
add_executable() to create an executable with this list
target_compile_definitions() to add macro definitions
target_include_directories() to configure the compiler's include path
target_compile_options() to set the compiler's options
target_link_options() to set the linker's options
add_custom_command() to add two post-build actions:
Print the size of the executable with arm-none-eabi-size
Create hex and bin files with arm-none-eabi-objcopy
Everything is pretty self-explanatory, except maybe:

$<$<CONFIG:Debug>:-Og>

This is a generator-expression.
Generator expressions are as ugly (IMHO) as they are powerful.
What does this one mean? If CONFIG is Debug, then add option -Og,
otherwise add nothing. Noice!]]


cmake_minimum_required(VERSION 3.15.3)

project(bsp1)

enable_language(CXX C ASM)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


set(STM32CUBEMX_GENERATED_FILES

	Core/Src/main.c
	Core/Src/stm32f7xx_it.c
	Core/Src/stm32f7xx_hal_msp.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_cortex.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_tim.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_tim_ex.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_rcc.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_rcc_ex.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_flash.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_flash_ex.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_gpio.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_dma.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_dma_ex.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_pwr.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_pwr_ex.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_i2c.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_i2c_ex.c
	Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_exti.c
	Core/Src/system_stm32f7xx.c


        Core/Inc/main.h
        Core/Inc/stm32f7xx_hal_conf.h
        Core/Inc/stm32f7xx_it.h

        Core/Src/main.c
        Core/Src/stm32f7xx_hal_msp.c
        Core/Src/stm32f7xx_it.c
        Core/Src/system_stm32f7xx.c

        startup_stm32f746xx.s)

set_source_files_properties(Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_exti.c
		Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_flash_ex.c
		Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_pwr.c
		PROPERTIES
		COMPILE_FLAGS -Wno-unused-parameter)

set(EXECUTABLE ${PROJECT_NAME}.out)

add_executable(${EXECUTABLE} ${STM32CUBEMX_GENERATED_FILES}
		Core/Src/application.cpp
		Core/Src/application.hpp)

target_compile_definitions(${EXECUTABLE} PRIVATE
        -DUSE_HAL_DRIVER
        -DSTM32F746xx
        )

target_include_directories(${EXECUTABLE} PRIVATE
        Core/Inc
        Drivers/STM32F7xx_HAL_Driver/Inc
		Drivers/STM32F7xx_HAL_Driver/Inc/Legacy
		Drivers/CMSIS/Device/ST/STM32F7xx/Include
        Drivers/CMSIS/Include
		Core/Src/
        )

target_compile_options(${EXECUTABLE} PRIVATE
        -mcpu=cortex-m4
        -mthumb
        -mfpu=fpv4-sp-d16
        -mfloat-abi=hard

        -fdata-sections
        -ffunction-sections

		-fno-exceptions

        -Wall
		-Wextra
		-pedantic

        $<$<CONFIG:Debug>:-Og>
        )

target_link_options(${EXECUTABLE} PRIVATE
        -T${CMAKE_SOURCE_DIR}/STM32F746NGHx_FLASH.ld
        -mcpu=cortex-m4
        -mthumb
        -mfpu=fpv4-sp-d16
        -mfloat-abi=hard
        -specs=nano.specs
        -lc
        -lm
        -lnosys
        -Wl,-Map=${PROJECT_NAME}.map,--cref
        -Wl,--gc-sections
				-Wl,--print-memory-usage
        )
# Improve clean target
set_target_properties(${EXECUTABLE} PROPERTIES ADDITIONAL_CLEAN_FILES
		"${PROJECT_NAME}.bin;${PROJECT_NAME}.hex;${PROJECT_NAME}.map")

# Print executable size
add_custom_command(TARGET ${EXECUTABLE}
        POST_BUILD
        COMMAND arm-none-eabi-size ${EXECUTABLE})

# Create hex file
add_custom_command(TARGET ${EXECUTABLE}
        POST_BUILD
        COMMAND arm-none-eabi-objcopy -O ihex ${EXECUTABLE} ${PROJECT_NAME}.hex
        COMMAND arm-none-eabi-objcopy -O binary ${EXECUTABLE} ${PROJECT_NAME}.bin)
