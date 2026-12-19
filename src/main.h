#define ENABLE_WIFI

#include <EPD_4in2_V2.h>
#include <GUI_Paint.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef ENABLE_WIFI
#include <wifi.h>
#endif

int main(void);
void initButtons();

bool clock_update_handler(__unused struct repeating_timer *t);
void key_press_handler(uint gpio, uint32_t event_mask);
// bool make_image(UBYTE* image, UWORD width, UWORD height);