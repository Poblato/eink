pico_sdk_init()

# generate an executable file
add_executable(epd ./src/main.c)

# add a compilation subdirectory
add_subdirectory(./lib/Config)
add_subdirectory(./lib/e-Paper)
add_subdirectory(./lib/Fonts)
add_subdirectory(./lib/GUI)
add_subdirectory(./examples)
add_subdirectory(./include)

# add a header directory
include_directories(./examples)
include_directories(./lib/Config)
include_directories(./lib/GUI)
include_directories(./lib/e-Paper)
include_directories(./lib/Fonts)
include_directories(./include)
include_directories(./src)

# enable usb output, disable uart output
pico_enable_stdio_usb(epd 1)
pico_enable_stdio_uart(epd 0)

# create map/bin/hex/uf2 file etc.
pico_add_extra_outputs(epd)

target_link_libraries(epd 
    examples ePaper GUI Fonts Config pico_stdlib hardware_spi pico_time wifi widget)
