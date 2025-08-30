cmake_minimum_required(VERSION 3.22)

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

###########################################################
# Set the project name
set(CMAKE_PROJECT_NAME gd32vw553_boot)

# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

find_program(CCACHE_FOUND ccache)
if(CCACHE_FOUND)
	set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE ccache)
	set_property(GLOBAL PROPERTY RULE_LAUNCH_LINK ccache)
endif(CCACHE_FOUND)

###########################################################
# Include toolchain file
set(CMAKE_SYSTEM_NAME       Generic)
set(CMAKE_SYSTEM_PROCESSOR  riscv)

set(CMAKE_C_COMPILER_FORCED TRUE)
set(CMAKE_CXX_COMPILER_FORCED TRUE)
set(CMAKE_C_COMPILER_ID GNU)
set(CMAKE_CXX_COMPILER_ID GNU)

# Some default GCC settings
# riscv64-unknown-elf- must be part of path environment
set(TOOLCHAIN_PREFIX                riscv64-unknown-elf-)

set(CMAKE_C_COMPILER                ${TOOLCHAIN_PREFIX}gcc)
set(CMAKE_ASM_COMPILER              ${CMAKE_C_COMPILER})
set(CMAKE_CXX_COMPILER              ${TOOLCHAIN_PREFIX}g++)
set(CMAKE_LINKER                    ${TOOLCHAIN_PREFIX}g++)
set(CMAKE_OBJCOPY                   ${TOOLCHAIN_PREFIX}objcopy)
set(CMAKE_SIZE                      ${TOOLCHAIN_PREFIX}size)
set(CMAKE_OpenOCD                   "E:/Program Files/NucleiStudio/toolchain/openocd/bin/openocd.exe")


set(CMAKE_EXECUTABLE_SUFFIX_ASM     ".elf")
set(CMAKE_EXECUTABLE_SUFFIX_C       ".elf")
set(CMAKE_EXECUTABLE_SUFFIX_CXX     ".elf")

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# MCU specific flags
set(TARGET_FLAGS "-march=rv32imac -mabi=ilp32 -mcmodel=medlow -msave-restore")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${TARGET_FLAGS}")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ffunction-sections -fdata-sections -fno-common")


if(CMAKE_BUILD_TYPE MATCHES Debug)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Og -g -gdwarf-2")
endif()
if(CMAKE_BUILD_TYPE MATCHES Release)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3")
endif()
if(CMAKE_BUILD_TYPE MATCHES RelWithDebInfo)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -g")
endif()
if(CMAKE_BUILD_TYPE MATCHES MinSizeRel)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Os -flto")
    # 对应汇编和链接也开启 LTO
    set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} -flto")
    set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} -flto")
endif()

set(CMAKE_ASM_FLAGS "${CMAKE_C_FLAGS} -x assembler-with-cpp -MMD -MP")

set(CMAKE_C_LINK_FLAGS "${CMAKE_C_FLAGS}")
set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} -T \"${CMAKE_SOURCE_DIR}/mbl.lds\"")
set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} -nostartfiles -Xlinker")
# 使用 newlib-nano 以减小 C 库体积，并链接 libgloss 以提供 syscalls 桩
set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} --gc-sections --specs=nano.specs --specs=nosys.specs")
set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} -Wl,--just-symbols=${CMAKE_SOURCE_DIR}/ROM-EXPORT/symbol/rom_symbol_m.gcc")
set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} -Wl,--print-memory-usage")
set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} -Wl,--no-warn-rwx-segment")
##########################################################

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# must need 
enable_language(C ASM)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
)

# 汇编的宏定义
# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
    stm32cubemx
    # Add user defined libraries
)

##########################################################
add_library(stm32cubemx INTERFACE)

# C的宏定义
target_compile_definitions(stm32cubemx INTERFACE 
    EXEC_USING_STD_PRINTF
)

target_include_directories(stm32cubemx INTERFACE
    boot/Include/    
    config/

    ROM-EXPORT/bootloader/
    ROM-EXPORT/halcomm/
    ROM-EXPORT/mbedtls-2.17.0-rom/include/

    platform/riscv/gd32vw55x/
    platform/riscv/NMSIS/Core/Include
    platform/GD32VW55x_standard_peripheral/Include
    platform/GD32VW55x_standard_peripheral
    platform/src/
)

file(GLOB SRC_APP_0 boot/Source/*.c)

target_sources(stm32cubemx INTERFACE
    ${SRC_APP_0}

    platform/GD32VW55x_standard_peripheral/Source/gd32vw55x_eclic.c
    platform/GD32VW55x_standard_peripheral/Source/gd32vw55x_fmc.c
    platform/GD32VW55x_standard_peripheral/Source/gd32vw55x_gpio.c
    platform/GD32VW55x_standard_peripheral/Source/gd32vw55x_rcu.c
    platform/GD32VW55x_standard_peripheral/Source/gd32vw55x_usart.c
    platform/riscv/gd32vw55x/system_gd32vw55x.c

    platform/riscv/env/handlers.c
    platform/riscv/env/env_init.c

    platform/src/init_rom_symbol.c
    platform/riscv/arch/lib/lib_hook_mbl.c

    platform/riscv/env/entry.S
    platform/riscv/env/start.S
)

##########################################################
# For Download & Debug
set(ELF_FILE ${PROJECT_NAME}.elf)
set(HEX_FILE ${PROJECT_NAME}.hex)
set(BIN_FILE ${PROJECT_NAME}.bin)
set(DFU_FILE ${PROJECT_NAME}.dfu)

# PRE_BUILD（预构建）、PRE_LINK（链接前）和POST_BUILD（构建后）用于指定自定义命令在构建过程中的执行时机。
add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -Obinary -S ${ELF_FILE} ${BIN_FILE}
    COMMAND ${CMAKE_OBJCOPY} -Oihex  ${ELF_FILE} ${HEX_FILE}
    COMMENT "Building ${PROJECT_NAME}.bin and ${PROJECT_NAME}.hex"
)

# print size
add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_SIZE} --format=berkeley ${PROJECT_NAME}.elf
    COMMENT "Invoking: Cross ARM GNU Print Size"
)

# make openocd_flash
add_custom_target(openocd_flash
	COMMAND ${CMAKE_OpenOCD} -f "${CMAKE_SOURCE_DIR}/nuclei_sdk/SoC/gd32vf103/Board/gd32vf103v_rvstar/openocd_gd32vf103.cfg" -c "program gd32vf103.elf verify reset exit"
	COMMENT "USE OpenOCD to make flash at ${APP_ADDR}"
)
