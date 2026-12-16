add_library(widget)

target_sources(widget
    PRIVATE
    widget.c
    PUBLIC
    FILE_SET HEADERS
    FILES
    widget.h

)

target_link_libraries(widget
    pico_stdlib
)