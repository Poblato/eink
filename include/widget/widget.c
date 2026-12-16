#include <widget.h>

struct Widget create_widget(uint32_t width, uint32_t height, uint32_t x, uint32_t y)
{
    struct Widget w = {
        width = width,
        height = height,
        x = x,
        y = y
    };
    return w;
}

void delete_widget(struct Widget* widget)
{
    
}

int draw_widget(struct Widget* widget)
{
    return 0;
}