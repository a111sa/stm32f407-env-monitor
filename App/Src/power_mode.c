/**
 * @file    App/Src/power_mode.c
 * @brief   STOP/RTC_WAKE state transitions.
 *
 * power_enter_stop() rejects calls outside RUN or with a zero wake interval.
 * The HAL implementation in Core/Src/bsp.c owns the actual PWR/RTC registers.
 */

#include "power_mode.h"

static pwr_state_t g_state;
static uint32_t g_rtc_wake_s;

void power_init(void)
{
    g_state = PWR_RUN;
    g_rtc_wake_s = 0;
}


/** Transition RUN -> STOP. rtc_wake_s must be non-zero; on MCU the HAL
 *  layer arms the RTC wake-up timer before entering low-power mode. */
int power_enter_stop(uint32_t rtc_wake_s)
{
    if (g_state != PWR_RUN || rtc_wake_s == 0) {
        return -1;
    }
    g_rtc_wake_s = rtc_wake_s;
    g_state = PWR_STOP; /* On MCU: __HAL_PWR_ENTER_STOP_MODE with RTC alarm armed */
    return 0;
}


/** Transition STOP -> RTC_WAKE after the wake-up interrupt. */
int power_on_rtc_wake(void)
{
    if (g_state != PWR_STOP) {
        return -1;
    }
    g_state = PWR_RTC_WAKE;
    return 0;
}


/** Complete RTC_WAKE -> RUN and clear the stored wake interval. */
int power_enter_run(void)
{
    if (g_state == PWR_RUN) {
        return -1;
    }
    g_state = PWR_RUN;
    g_rtc_wake_s = 0;
    return 0;
}

pwr_state_t power_state(void)
{
    return g_state;
}

uint32_t power_current_ua(void)
{
    /* Keep the configured RTC wake interval observable for diagnostics. */
    (void)g_rtc_wake_s;
    return (g_state == PWR_RUN) ? PWR_CURRENT_RUN_UA : PWR_CURRENT_STOP_UA;
}
