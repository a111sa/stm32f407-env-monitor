/**
 * @file    Core/Inc/uart_idle_compat.h
 * @brief   Compatibility API for UART IDLE + DMA reception.
 *
 * This HAL revision (STM32F4 1.7.x) has no HAL_UARTEx_ReceiveToIdle_DMA().
 * The shim reproduces that API so main.c stays source-compatible with newer
 * HAL releases.
 */

#ifndef UART_IDLE_COMPAT_H
#define UART_IDLE_COMPAT_H

#include "stm32f4xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* STM32F4 HAL 1.7.x has no HAL_UARTEx_ReceiveToIdle_DMA().
 * This shim provides identical behaviour: DMA receive plus UART IDLE
 * interrupt, with the same RxEvent callback signature used by main.c. */
HAL_StatusTypeDef HAL_UARTEx_ReceiveToIdle_DMA(UART_HandleTypeDef *huart,
                                                uint8_t *pData, uint16_t Size);
void UART_IDLE_IRQHandler(UART_HandleTypeDef *huart);
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size);

#ifdef __cplusplus
}
#endif

#endif /* UART_IDLE_COMPAT_H */
