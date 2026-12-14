/**
 * @file    App/Src/../../Core/Src/stm32f4xx_it.c
 * @brief   Cortex-M4 interrupt handlers.
 *
 * I2C event/error, USART1 (including the IDLE shim), DMA2 stream 5 and RTC
 * wake-up are forwarded to the corresponding HAL handlers.
 */

#include "main.h"
#include "stm32f4xx_it.h"
#include "uart_idle_compat.h"

/* SVC_Handler, PendSV_Handler and SysTick_Handler are provided by FreeRTOS
 * via the macros in FreeRTOSConfig.h; do not define them here. */

void NMI_Handler(void) { }
void HardFault_Handler(void) { while (1) { } }
void MemManage_Handler(void) { while (1) { } }
void BusFault_Handler(void) { while (1) { } }
void UsageFault_Handler(void) { while (1) { } }
void DebugMon_Handler(void) { }

void I2C1_EV_IRQHandler(void)
{
    HAL_I2C_EV_IRQHandler(&hi2c1);
}

void I2C1_ER_IRQHandler(void)
{
    HAL_I2C_ER_IRQHandler(&hi2c1);
}

void USART1_IRQHandler(void)
{
    HAL_UART_IRQHandler(&huart1);
    UART_IDLE_IRQHandler(&huart1);
}

void DMA2_Stream5_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_usart1_rx);
}

void RTC_WKUP_IRQHandler(void)
{
    HAL_RTCEx_WakeUpTimerIRQHandler(&hrtc);
}
