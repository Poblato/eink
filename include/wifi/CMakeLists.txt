add_library(wifi)

target_sources(wifi 
    PRIVATE
    wifi.c
    keys.h
    lwipopts.h
    PUBLIC
    FILE_SET HEADERS
    FILES
    wifi.h
)

target_link_libraries(wifi pico_stdlib pico_cyw43_arch_lwip_threadsafe_background pico_lwip_sntp pico_aon_timer pico_sync)