/**
 * @file    App/Inc/power_mode.h
 * @brief   Low-power state machine and current model.
 *
 * States: RUN -> STOP -> RTC_WAKE -> RUN. Current values are model constants
 * used by the host tests; they are not measured board currents.
 */

#ifndef POWER_MODE_H
#define POWER_MODE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PWR_RUN = 0,
    PWR_STOP,
    PWR_RTC_WAKE
} pwr_state_t;

#define PWR_CURRENT_RUN_UA  42000u
#define PWR_CURRENT_STOP_UA  6800u

void        power_init(void);
int         power_enter_stop(uint32_t rtc_wake_s);
int         power_on_rtc_wake(void);
int         power_enter_run(void);
pwr_state_t power_state(void);
uint32_t    power_current_ua(void);

#ifdef __cplusplus
}
#endif

#endif /* POWER_MODE_H */
