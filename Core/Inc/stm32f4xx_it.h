/**
 * @file    Core/Inc/stm32f4xx_it.h
 * @brief   Interrupt handler declarations.
 *
 * SVC/PendSV/SysTick are supplied by FreeRTOS through FreeRTOSConfig.h and
 * must not be redefined here.
 */

#ifndef STM32F4XX_IT_H
#define STM32F4XX_IT_H

void NMI_Handler(void);
void HardFault_Handler(void);
void MemManage_Handler(void);
void BusFault_Handler(void);
void UsageFault_Handler(void);
void SVC_Handler(void);
void DebugMon_Handler(void);
void PendSV_Handler(void);
void SysTick_Handler(void);

void I2C1_EV_IRQHandler(void);
void I2C1_ER_IRQHandler(void);
void USART1_IRQHandler(void);
void DMA2_Stream5_IRQHandler(void);
void RTC_WKUP_IRQHandler(void);

#endif /* STM32F4XX_IT_H */
