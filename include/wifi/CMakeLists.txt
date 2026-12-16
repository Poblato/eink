add_library(wifi)

target_sources(wifi
  PRIVATE
    wifi.c
    keys.h
    lwipopts.h

  PUBLIC
    FILE_SET publicHeaders
    TYPE HEADERS
    FILES
      wifi.h
)

target_link_libraries(wifi pico_stdlib pico_cyw43_arch_none)
