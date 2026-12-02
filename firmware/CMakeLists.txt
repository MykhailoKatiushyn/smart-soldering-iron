cmake_minimum_required(VERSION 3.22)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)

project(smart-soldering-iron C ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CPU_FLAGS "-mcpu=cortex-m0plus -mthumb")

set(CMAKE_C_FLAGS "${CPU_FLAGS} -Wall -Wextra -fdata-sections -ffunction-sections")
set(CMAKE_C_FLAGS_DEBUG "-O0 -g3")
set(CMAKE_C_FLAGS_RELEASE "-O2 -g0")
set(CMAKE_ASM_FLAGS "${CPU_FLAGS} -x assembler-with-cpp")

set(LINKER_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/STM32G030XX_FLASH.ld")
set(CMAKE_EXE_LINKER_FLAGS "${CPU_FLAGS} -T${LINKER_SCRIPT} -Wl,--gc-sections -specs=nano.specs -specs=nosys.specs -Wl,-Map=${PROJECT_NAME}.map")

set(SOURCES
    Src/main.c
    Src/rcc.c
    Src/systick.c
    Src/iwdg.c
    Src/buttons_fsm.c
    Src/system_stm32g0xx.c
    Src/sysmem.c
    Src/syscalls.c
    startup_stm32g030xx.s
)

add_executable(${PROJECT_NAME} ${SOURCES})

set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".elf")

target_include_directories(${PROJECT_NAME} PRIVATE
    Inc
    Drivers/CMSIS/Include
    Drivers/CMSIS/Device/ST/STM32G0xx/Include
)

target_compile_definitions(${PROJECT_NAME} PRIVATE STM32G030xx)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND arm-none-eabi-objcopy -O binary $<TARGET_FILE:${PROJECT_NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.bin
    COMMAND arm-none-eabi-objcopy -O ihex $<TARGET_FILE:${PROJECT_NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.hex
    COMMAND arm-none-eabi-size --format=berkeley $<TARGET_FILE:${PROJECT_NAME}>
)