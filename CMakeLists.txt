cmake_minimum_required(VERSION 3.22)

project(STM32F4xx_grblHAL LANGUAGES C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(MCU_FAMILY STM32F407xx)
set(MCU_CPU cortex-m4)
set(LINKER_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/STM32F407VETX_FLASH.ld")

add_subdirectory(grbl)
add_subdirectory(openpnp)
add_subdirectory(motors)

file(GLOB DRIVER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/*.c"
)

file(GLOB HAL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32F4xx_HAL_Driver/Src/*.c"
)

add_executable(grblhal
    ${DRIVER_SOURCES}
    ${HAL_SOURCES}
    "${CMAKE_CURRENT_SOURCE_DIR}/StartupF407/startup_stm32f407vgtx.s"
)

target_link_libraries(grblhal PRIVATE
    grbl
    openpnp
    motors
)

target_include_directories(grblhal PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/Inc"
    "${CMAKE_CURRENT_SOURCE_DIR}/grbl"
    "${CMAKE_CURRENT_SOURCE_DIR}/openpnp"
    "${CMAKE_CURRENT_SOURCE_DIR}/motors"
    "${CMAKE_CURRENT_SOURCE_DIR}/trinamic"
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/CMSIS/Include"
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/CMSIS/Device/ST/STM32F4xx/Include"
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32F4xx_HAL_Driver/Inc"
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32F4xx_HAL_Driver/Inc/Legacy"
)

target_compile_definitions(grblhal PRIVATE
    USE_HAL_DRIVER
    ${MCU_FAMILY}
    HSE_VALUE=8000000
    OVERRIDE_MY_MACHINE=1
)

target_compile_options(grblhal PRIVATE
    -mcpu=${MCU_CPU}
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    -ffunction-sections
    -fdata-sections
    -include "${CMAKE_CURRENT_SOURCE_DIR}/Inc/my_machine_clion.h"

    # Debug：保留源码和调试信息，适合 CLion 断点、单步调试。
    $<$<CONFIG:Debug>:-Og>
    $<$<CONFIG:Debug>:-g3>
    # Release：优化代码体积并关闭调试信息，适合正式烧录。
    $<$<CONFIG:Release>:-Os>
    $<$<CONFIG:Release>:-g0>
)

target_link_options(grblhal PRIVATE
    -mcpu=${MCU_CPU}
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    --specs=nano.specs
    --specs=nosys.specs
    "-T${LINKER_SCRIPT}"
    "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/grblhal.map"
    -Wl,--gc-sections
    -Wl,--print-memory-usage
)

set_target_properties(grblhal PROPERTIES
    SUFFIX ".elf"
)

add_custom_command(TARGET grblhal POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex
            "$<TARGET_FILE:grblhal>"
            "${CMAKE_CURRENT_BINARY_DIR}/grblhal.hex"
    COMMAND ${CMAKE_OBJCOPY} -O binary
            "$<TARGET_FILE:grblhal>"
            "${CMAKE_CURRENT_BINARY_DIR}/grblhal.bin"
    COMMAND ${CMAKE_SIZE} "$<TARGET_FILE:grblhal>"
)
