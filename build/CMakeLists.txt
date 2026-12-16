cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/pico_sdk_init.cmake)
project(Pico_ePaper_Code)

set(PICO_BOARD pico2_w CACHE STRING "Board type")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "../bin")
set(CMAKE_SOURCE_DIR "../src")

pico_sdk_init()

add_subdirectory(../ ./build_cache)
