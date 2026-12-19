// #include "EPD_Test.h"   //Examples
#include <main.h>

volatile bool update_clock;
volatile bool key0_pressed;
volatile bool key1_pressed;
#ifdef ENABLE_WIFI
struct timespec ts;
struct tm tm;
#endif

#define GPIO_KEY0 15
#define GPIO_KEY1 17

int main(void)
{
	DEV_Delay_ms(500); 

    stdio_init_all();

    printf("wait for serial monitor to wake up");
    DEV_Delay_ms(2000);

    // init button press handlers
    printf("Init Button GPIO\n");
    initButtons();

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
    UBYTE* blackImage;
    // if (make_image(image, EPD_4IN2_V2_WIDTH, EPD_4IN2_V2_HEIGHT) != 0)
    // {
    //     return -1;
    // }
    UWORD Imagesize = ((EPD_4IN2_V2_WIDTH % 8 == 0)? (EPD_4IN2_V2_WIDTH / 8 ): (EPD_4IN2_V2_WIDTH / 8 + 1)) * EPD_4IN2_V2_HEIGHT;
    if((blackImage = (UBYTE *)malloc(Imagesize)) == NULL) {
        printf("Failed to apply for black memory...\r\n");
        return -1;
    }
    Paint_NewImage(blackImage, EPD_4IN2_V2_WIDTH, EPD_4IN2_V2_HEIGHT, 0, WHITE);

    // draw on image
    printf("Draw on image\r\n");
    Paint_SelectImage(blackImage);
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
    EPD_4IN2_V2_Display(blackImage);

    #ifdef ENABLE_WIFI
    printf("Init Wifi and SNTP\n");
    // init Wi-Fi
    initWifi();
    // start SNTP application
    initSNTP();
    #endif

    // init timer
    repeating_timer_t clock_timer;
    if (!add_repeating_timer_ms(-1000, clock_update_handler, NULL, &clock_timer))
    {
        printf("Failed to create clock timer\r\n");
        return -1;
    }
    update_clock = false;
    Paint_NewImage(blackImage, 120, 50, 0, WHITE);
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
            #ifdef ENABLE_WIFI
            if (aon_timer_is_initialised)
            {
                get_time_utc(&ts);
                pico_localtime_r(&(ts.tv_sec), &tm);
                printf("%s: %s", tm.tm_isdst ? "BST": "GMT", asctime(&tm));
            }
            else
            {
                printf("aon timer not initialised\n");
            }
            #endif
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
            EPD_4IN2_V2_PartialDisplay(blackImage, 200, 80, 320, 130);
        }
        if(key1_pressed)
        {
            printf("Key 1 pressed; exiting");
            break;
        }
    }

    EPD_4IN2_V2_Sleep();
    DEV_Module_Exit();
    free(blackImage);

    return 0;
}

void initButtons()
{
    key0_pressed = false;
    key1_pressed = false;
    gpio_init(GPIO_KEY0);
    gpio_init(GPIO_KEY1);
    gpio_set_dir(GPIO_KEY0, GPIO_IN);
    gpio_set_dir(GPIO_KEY1, GPIO_IN);
    gpio_pull_up(GPIO_KEY0);
    gpio_pull_up(GPIO_KEY1);
    gpio_set_irq_enabled(GPIO_KEY0, GPIO_IRQ_EDGE_FALL, true);
    gpio_set_irq_enabled(GPIO_KEY1, GPIO_IRQ_EDGE_FALL, true);
    gpio_set_irq_callback(key_press_handler);
}

bool clock_update_handler(__unused struct repeating_timer *t)
{
    update_clock = true;
    return true;
}

void key_press_handler(uint gpio, uint32_t event_mask)
{
    printf("GPIO interrupt");
    if (gpio == GPIO_KEY0)
    {
        printf("Key 0 Pressed\n");
        key0_pressed = true;
    }
    else if (gpio == GPIO_KEY1)
    {
        printf("Key 1 Pressed\n");
        key1_pressed = true;
    }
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