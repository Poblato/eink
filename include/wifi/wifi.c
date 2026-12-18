// Helpful references
// https://datasheets.raspberrypi.com/pico/raspberry-pi-pico-c-sdk.pdf
// https://datasheets.raspberrypi.com/pico/getting-started-with-pico.pdf
// https://www.i-programmer.info/programming/148-hardware/16031-the-picow-in-c-a-better-connect.html
// https://github.com/raspberrypi/pico-examples/tree/master/pico_w

#include <wifi.h>
#include <keys.h>
#include <lwipopts.h>

void initWifi()
{
    uint32_t Country = CYW43_COUNTRY_UK; // Append country to the end (replace USA if not USA)
    uint32_t AuthType = CYW43_AUTH_WPA2_AES_PSK; // Other Auth types: CYW43_AUTH_OPEN, CYW43_AUTH_WPA_TKIP_PSK, CYW43_AUTH_WPA2_MIXED_PSK
    uint32_t waitTime_s = 10;

    // Initialize onboard wifi chip with specified country settings
    // Variations:
    // cyw43_arch_init () - initialize with default country
    if (cyw43_arch_init_with_country(Country))
    {
        printf("Wi-Fi init failed\n");
        return;
    }

    printf("Wi-Fi initialized\n");
    
    // Enable client mode
    // Variations:
    // cyw43_arch_enable_ap_mode(ssid, password, auth) - enables server mode (access point)
    cyw43_arch_enable_sta_mode();

    // Connect to a network or timeout in 10 seconds.
    // Variations:
    // cyw43_arch_wifi_connect_timeout_ms(ssid, password, auth, waitTime)
    int status;
    cyw43_arch_wifi_connect_async(WIFI_SSID, WIFI_PW, AuthType);
    for (uint32_t i = 0; i < waitTime_s; i++)
    {
        status = cyw43_wifi_link_status(&cyw43_state, CYW43_ITF_STA);
        if (status == CYW43_LINK_JOIN)
        {
            printf("Wi-Fi connected\n");
            return;
        }
        else if (status < 0)
        {
            printf("Breaking out of loop\n");
            break;
        }
        sleep_ms(1000);
    }
    printf("Wi-Fi connection failed, error code: %d\n", status);
    
    while (true)
    {
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
        sleep_ms(500);
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
        sleep_ms(500);
    }
}
