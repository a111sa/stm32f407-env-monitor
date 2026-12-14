/**
 * @file    Core/Inc/bsp.h
 * @brief   Board support package public API.
 *
 * Initialises clock, GPIO, I2C1, USART1, RTC and the STOP-mode entry point.
 */

#ifndef BSP_H
#define BSP_H

#include "main.h"

void BSP_Init(void);
void BSP_EnterStopMode(uint32_t rtc_wake_seconds);

#endif /* BSP_H */
