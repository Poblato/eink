#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// how to deal with multicolour widgets?
// up to 3 image objects?
// need to register the images with the paint class
// allocate each their own memory or use one global set?

struct Widget {
    uint32_t x;
    uint32_t y;
    uint32_t width;
    uint32_t height;
};

// allocates memory for widget and returns struct
struct Widget create_widget(uint32_t width, uint32_t height, uint32_t x, uint32_t y);
// frees memory, safely deleting a widget struct
void delete_widget(struct Widget* widget);
// update the segment of the screen
int draw_widget(struct Widget* widget);