cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/pico_sdk_init.cmake)
project(Pico_ePaper_Code)

set(PICO_BOARD pico2_w CACHE STRING "Board type")

pico_sdk_init()

# set build directory

# add a compilation subdirectory
add_subdirectory(lib/Config)
add_subdirectory(lib/e-Paper)
add_subdirectory(lib/Fonts)
add_subdirectory(lib/GUI)
add_subdirectory(examples)

# add a header directory
include_directories(examples)
include_directories(./lib/Config)
include_directories(./lib/GUI)
include_directories(./lib/e-Paper)
include_directories(.lib/Fonts)
include_directories(./include)
include_directories(./)

# generate an executable file
add_executable(epd main.c)

# enable usb output, disable uart output
pico_enable_stdio_usb(epd 1)
pico_enable_stdio_uart(epd 0)

# create map/bin/hex/uf2 file etc.
pico_add_extra_outputs(epd)

target_link_libraries(epd examples ePaper GUI Fonts Config 
    pico_stdlib hardware_spi pico_time pico_cyw43_arch_lwip_threadsafe_background)