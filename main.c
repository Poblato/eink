// #include "EPD_Test.h"   //Examples
#include <main.h>

volatile bool update_clock;
// uint32_t Country = CYW43_COUNTRY_UK;
// uint32_t AuthType = CYW43_AUTH_WPA2_AES_PSK; // Other Auth types: CYW43_AUTH_OPEN, CYW43_AUTH_WPA_TKIP_PSK, CYW43_AUTH_WPA2_MIXED_PSK

int main(void)
{
	DEV_Delay_ms(500); 

    stdio_init_all();

    printf("wait for serial monitor to wake up");
    DEV_Delay_ms(2000);

    printf("Init Dev Module\r\n");
    if(DEV_Module_Init()!=0){
        return -1;
    }

    printf("e-Paper Init and Clear...\r\n");
    EPD_4IN2_V2_Init();
    EPD_4IN2_V2_Clear();
    DEV_Delay_ms(500);

    // Define and allocate image
    printf("Create new image\r\n");
    UBYTE* image;
    // if (make_image(image, EPD_4IN2_V2_WIDTH, EPD_4IN2_V2_HEIGHT) != 0)
    // {
    //     return -1;
    // }
    UWORD Imagesize = ((EPD_4IN2_V2_WIDTH % 8 == 0)? (EPD_4IN2_V2_WIDTH / 8 ): (EPD_4IN2_V2_WIDTH / 8 + 1)) * EPD_4IN2_V2_HEIGHT;
    if((image = (UBYTE *)malloc(Imagesize)) == NULL) {
        printf("Failed to apply for black memory...\r\n");
        return -1;
    }
    Paint_NewImage(image, EPD_4IN2_V2_WIDTH, EPD_4IN2_V2_HEIGHT, 0, WHITE);

    // draw on image
    printf("Draw on image\r\n");
    Paint_SelectImage(image);
    Paint_Clear(WHITE);
    Paint_DrawPoint(10, 80, BLACK, DOT_PIXEL_1X1, DOT_STYLE_DFT);
    Paint_DrawLine(20, 70, 70, 120, BLACK, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
    Paint_DrawRectangle(20, 70, 70, 120, BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
    Paint_DrawCircle(45, 95, 20, BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
    // i think colours are FG, BG?
    // coords are x, y where 0,0 is top right?
    Paint_DrawString_EN(10, 0, "Six Seveeeen", &Font16, BLACK, WHITE);
    Paint_DrawNum(10, 33, 67676767, &Font12, BLACK, WHITE);

    // display image
    printf("Display image \r\n");
    EPD_4IN2_V2_Display(image);

    // init Wi-Fi
    // initWifi(ssid, pw, Country, AuthType);

    // init timer
    repeating_timer_t clock_timer;
    if (!add_repeating_timer_ms(-1000, clock_update_handler, NULL, &clock_timer))
    {
        printf("Failed to create clock timer\r\n");
        return -1;
    }
    update_clock = false;
    Paint_NewImage(image, 120, 50, 0, WHITE);
    PAINT_TIME sPaint_time;
    sPaint_time.Hour = 12;
    sPaint_time.Min = 34;
    sPaint_time.Sec = 56;

    while(1)
    {
        if(update_clock)
        {
            update_clock = false;
            printf("Updating Clock...\r\n");
            sPaint_time.Sec = sPaint_time.Sec + 1;
            if (sPaint_time.Sec == 60) {
                sPaint_time.Min = sPaint_time.Min + 1;
                sPaint_time.Sec = 0;
                if (sPaint_time.Min == 60) {
                    sPaint_time.Hour =  sPaint_time.Hour + 1;
                    sPaint_time.Min = 0;
                    if (sPaint_time.Hour == 24) {
                        sPaint_time.Hour = 0;
                        sPaint_time.Min = 0;
                        sPaint_time.Sec = 0;
                    }
                }
            }
            Paint_Clear(WHITE);
            Paint_DrawRectangle(1, 1, 120, 50, BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
            Paint_DrawTime(10, 15, &sPaint_time, &Font20, WHITE, BLACK);
            EPD_4IN2_V2_PartialDisplay(image, 200, 80, 320, 130);
        }
    }

    EPD_4IN2_V2_Sleep();
    DEV_Module_Exit();
    free(image);

    return 0;
}

bool clock_update_handler(__unused struct repeating_timer *t)
{
    update_clock = true;
    return true;
}

// bool make_image(UBYTE* image, UWORD width, UWORD height)
// {
//     UWORD Imagesize = ((width % 8 == 0)? (width / 8 ): (width / 8 + 1)) * height;
//     if((image = (UBYTE *)malloc(Imagesize)) == NULL) {
//         printf("Failed to apply for memory...\r\n");
//         return -1;
//     }
//     return 0;
// }