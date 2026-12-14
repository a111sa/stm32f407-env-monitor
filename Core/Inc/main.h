/**
 * @file    App/../Core/Inc/main.h
 * @brief   Global peripheral handles and firmware version string.
 *
 * The UART DMA and RTC handles are defined in bsp.c and referenced by the
 * interrupt file and HAL MSP callbacks.
 */

#ifndef MAIN_H
#define MAIN_H

#include "stm32f4xx_hal.h"

#define FW_VERSION "1.0.0"

extern I2C_HandleTypeDef hi2c1;
extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_usart1_rx;
extern RTC_HandleTypeDef hrtc;

#endif /* MAIN_H */
