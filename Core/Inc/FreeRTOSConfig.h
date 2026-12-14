/**
 * @file    Core/Inc/FreeRTOSConfig.h
 * @brief   FreeRTOS kernel configuration for the monitoring node.
 *
 * Sets the Cortex-M4F clock/tick, enables mutexes (required by the shared I2C
 * bus), static allocation (the OSAL wrappers allocate task/queue control
 * blocks statically) and both stack-overflow and malloc-failure hooks. The
 * handler remaps below bind the kernel vectors to the CMSIS names.
 *
 * @note    INCLUDE_vTaskSuspend must stay enabled: the OSAL maps WAIT_FOREVER
 * to portMAX_DELAY, which only blocks indefinitely when this API is present.
 * The matching hook implementations live in Common/Src/osal_freertos.c.
 */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include "stm32f4xx.h"

/* Scheduling: preemptive with round-robin time slicing among equal priorities. */
#define configUSE_PREEMPTION                1
#define configUSE_TIME_SLICING              1
#define configUSE_IDLE_HOOK                 0
#define configUSE_TICK_HOOK                 0
/* Core clock and tick rate: 168 MHz SYSCLK, 1 ms tick. */
#define configCPU_CLOCK_HZ                  (168000000UL)
#define configTICK_RATE_HZ                  (1000)
#define configMAX_PRIORITIES                (7)
#define configMINIMAL_STACK_SIZE            (128)
#define configMAX_TASK_NAME_LEN             (16)
#define configUSE_16_BIT_TICKS              0
#define configIDLE_SHOULD_YIELD             1
/* Synchronisation primitives: mutexes protect the shared I2C1 bus. */
#define configUSE_MUTEXES                   1
#define configUSE_RECURSIVE_MUTEXES         1
#define configUSE_COUNTING_SEMAPHORES       1
#define configUSE_QUEUE_SETS                0
#define configUSE_TASK_NOTIFICATIONS        1
/* Memory: static control blocks in OSAL plus a heap for FreeRTOS internals. */
#define configSUPPORT_STATIC_ALLOCATION     1
#define configSUPPORT_DYNAMIC_ALLOCATION    1
#define configTOTAL_HEAP_SIZE               ((size_t)(20 * 1024))
/* Diagnostics: hooks are implemented in osal_freertos.c. */
#define configCHECK_FOR_STACK_OVERFLOW      2
#define configUSE_MALLOC_FAILED_HOOK        1

/* Cortex-M4 has 4 priority bits; FreeRTOS reserves the lowest for the kernel
 * and disallows API calls from interrupts above MAX_SYSCALL priority. */
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY         15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY    5
#define configPRIO_BITS                                 4
#define configKERNEL_INTERRUPT_PRIORITY \
    (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

#define vPortSVCHandler        SVC_Handler
#define xPortPendSVHandler     PendSV_Handler
#define xPortSysTickHandler    SysTick_Handler

#define INCLUDE_vTaskDelay              1
#define INCLUDE_vTaskDelete             1
#define INCLUDE_vTaskSuspend            1
#define INCLUDE_xTaskGetTickCount       1
#define INCLUDE_xQueueGetLength         1

#endif /* FREERTOS_CONFIG_H */
