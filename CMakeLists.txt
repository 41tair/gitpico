cmake_minimum_required(VERSION 3.13)

# Locate the Pico SDK before project() initializes the cross compiler.
if(NOT PICO_SDK_PATH AND DEFINED ENV{PICO_SDK_PATH})
    set(PICO_SDK_PATH "$ENV{PICO_SDK_PATH}")
endif()
if(NOT PICO_SDK_PATH)
    message(FATAL_ERROR
        "Pico SDK not found. Set PICO_SDK_PATH or pass "
        "-DPICO_SDK_PATH=/path/to/pico-sdk to CMake.")
endif()

set(PICO_BOARD pico_w CACHE STRING "Target board")
include("${PICO_SDK_PATH}/external/pico_sdk_import.cmake")

project(pico_epaper_hello C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(pico_epaper_hello
    src/main.c
    lib/Config/DEV_Config.c
    lib/e-Paper/EPD_2in13_V4.c
)

target_include_directories(pico_epaper_hello PRIVATE
    lib/Config
    lib/e-Paper
)

target_compile_definitions(pico_epaper_hello PRIVATE
    DEBUG=0
)

target_link_libraries(pico_epaper_hello pico_stdlib hardware_spi)

pico_add_extra_outputs(pico_epaper_hello)
