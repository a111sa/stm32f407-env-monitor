/**
 * @file    Core/Src/uart_idle_compat.c
 * @brief   IDLE+DMA compatibility layer for older STM32F4 HAL.
 *
 * HAL_UARTEx_ReceiveToIdle_DMA() is mapped to HAL_UART_Receive_DMA() plus
 * UART_IT_IDLE. UART_IDLE_IRQHandler() computes the received byte count from
 * the DMA counter and forwards it to HAL_UARTEx_RxEventCallback().
 * HAL_UART_RxCpltCallback() reports full-buffer completion through the same
 * callback, so the frame parser always sees a continuous byte stream.
 *
 * @note    This file exists only for API compatibility; the application logic in
 * main.c is identical to projects that use a newer HAL.
 */

#include "uart_idle_compat.h"

/* Start a DMA receive and enable the line-idle interrupt. When the line
 * goes idle, UART_IDLE_IRQHandler computes the number of bytes received
 * and forwards it to HAL_UARTEx_RxEventCallback(), matching the API of
 * newer STM32F4 HAL releases. */
HAL_StatusTypeDef HAL_UARTEx_ReceiveToIdle_DMA(UART_HandleTypeDef *huart,
                                                uint8_t *pData, uint16_t Size)
{
    HAL_StatusTypeDef status = HAL_UART_Receive_DMA(huart, pData, Size);
    if (status == HAL_OK) {
        __HAL_UART_ENABLE_IT(huart, UART_IT_IDLE);
    }
    return status;
}


/** Called from USART1_IRQHandler after HAL_UART_IRQHandler.
 *  The byte count is derived from the DMA remaining counter, because this
 *  HAL revision does not expose a receive-event size. */
void UART_IDLE_IRQHandler(UART_HandleTypeDef *huart)
{
    if (__HAL_UART_GET_FLAG(huart, UART_FLAG_IDLE) != RESET) {
        uint16_t received;
        __HAL_UART_CLEAR_IDLEFLAG(huart);
        received = (uint16_t)(huart->RxXferSize -
                              __HAL_DMA_GET_COUNTER(huart->hdmarx));
        HAL_UARTEx_RxEventCallback(huart, received);
    }
}

/* Full-buffer reception is reported through the same callback so that
 * the frame parser sees a continuous byte stream. */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {
        HAL_UARTEx_RxEventCallback(huart, huart->RxXferSize);
    }
}
