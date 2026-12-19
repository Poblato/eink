#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <pico/cyw43_arch.h>
#include <lwip/apps/sntp.h>
#include <pico/mutex.h>
#include <pico/aon_timer.h>
#include <pico/util/datetime.h>

static bool aon_timer_is_initialised = false;

// Set up the cyw43 in station mode and connect to the wifi network specified in keys.h
void initWifi();
// Start the SNTP process, which periodically synchronises the cyw43's internal clock with a time server
int initSNTP();
// Get the synchronised time from the cyw43
time_t getTime();
// callback for lwIP/SNTP to set the aon_timer to UTC (see lwipopts.h)
// this is called every time the application receives a valid NTP server response
void sntp_set_system_time_us(uint32_t sec, uint32_t us);
// callback for lwIP/SNTP to read system time (UTC) from the aon_timer
// when it needs to (eg) calculate the roundtrip transmission delay
void sntp_get_system_time_us(uint32_t *sec_ptr, uint32_t * us_ptr);
// function for user code to safely read the system time (UTC) asynchronously
int get_time_utc(struct timespec *ts_ptr);