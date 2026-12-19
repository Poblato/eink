// Helpful references
// https://datasheets.raspberrypi.com/pico/raspberry-pi-pico-c-sdk.pdf
// https://datasheets.raspberrypi.com/pico/getting-started-with-pico.pdf
// https://www.i-programmer.info/programming/148-hardware/16031-the-picow-in-c-a-better-connect.html
// https://github.com/raspberrypi/pico-examples/tree/master/pico_w

#include <wifi.h>
#include <keys.h>
#include <lwipopts.h>

// create a mutex to avoid reading the aon_timer at the same time as lwIP/SNTP is updating it 
auto_init_mutex(aon_timer_mutex);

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

int initSNTP()
{
    // set timezone to London
    setenv("TZ", "BST0GMT,M3.5.0/1,M10.5.0/2", 1);

    sntp_setoperatingmode(SNTP_OPMODE_POLL);
    sntp_init();

    // FIXME figure out DNS stuff
    // IP from ntppool.org
    // ip_addr_t addr = dns_resolve("europe.pool.ntp.org");
    // sntp_setserver(0, &addr);

    return 0;
}

void sntp_set_system_time_us(uint32_t sec, uint32_t us) 
{    
    static struct timespec ntp_ts;
    ntp_ts.tv_sec = sec;
    ntp_ts.tv_nsec = us * 1000;

    if (aon_timer_is_initialised) 
    {
        // wait up to 10ms to obtain exclusive access to the aon_timer
        if (mutex_enter_timeout_ms (&aon_timer_mutex, 10)) 
        {
            aon_timer_set_time(&ntp_ts);
            mutex_exit(&aon_timer_mutex);   // release the mutex as soon as possible
            printf("-> updated system time from NTP\n");
        } else 
        {
            printf("-> skipped NTP system time update (aon_timer was busy)\n");
        }
    } else 
    {
        // the aon_timer is uninitialised so we don't need exclusive access
        aon_timer_is_initialised = aon_timer_start(&ntp_ts);
        printf("-> initialised system time from NTP\n");
    }
}

void sntp_get_system_time_us(uint32_t *sec_ptr, uint32_t * us_ptr) 
{
    static struct timespec sys_ts;
    // we don't need exclusive access because we are on the background thread
    aon_timer_get_time(&sys_ts);
    *sec_ptr = sys_ts.tv_sec;
    *us_ptr = sys_ts.tv_nsec / 1000;
}

int get_time_utc(struct timespec *ts_ptr) 
{
    int retval = 1;
    if (mutex_enter_timeout_ms(&aon_timer_mutex, 10)) 
    {
        aon_timer_get_time(ts_ptr);
        mutex_exit(&aon_timer_mutex);
        retval = 0;
    }
    return retval;
}