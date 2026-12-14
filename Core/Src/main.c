/**
 * @file    Core/Src/main.c
 * @brief   Application entry point for the monitoring node.
 *
 * Creates three OSAL tasks and starts the scheduler. The UART receive is
 * restarted from the RxEvent callback to keep DMA running continuously.
 *
 * @note    target_samples=0 is intentional: the device is meant to run indefinitely.
 */

#include "main.h"
#include "bsp.h"
#include "osal.h"
#include "uart_idle_compat.h"

#include "app_tasks.h"
#include "sensor_bus.h"
#include "uart_frame.h"

#include "FreeRTOS.h"
#include "task.h"

#define CO2_FRAME_MAX 4

static monitor_ctx_t g_ctx;
static uart_frame_parser_t g_co2_parser;
static uint8_t g_uart_rx[128];

/* Called by the HAL when the UART line goes idle after a DMA burst.
 * Frame length is unknown in advance; the incremental parser handles it. */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size)
{
    uart_frame_t frames[CO2_FRAME_MAX];

    if (huart->Instance != USART1) {
        return;
    }
    (void)uart_frame_feed(&g_co2_parser, g_uart_rx, size, frames, CO2_FRAME_MAX);
    /* frames[i].data contains the CO2 payload; integrate into env_sample_t
     * in task_acquire() as required by the specific sensor wiring. */
    HAL_UARTEx_ReceiveToIdle_DMA(huart, g_uart_rx, sizeof(g_uart_rx));
}

int main(void)
{
    BSP_Init();
    sensor_bus_init();
    uart_frame_init(&g_co2_parser);

    /* target_samples = 0 keeps the acquisition task running forever. */
    monitor_init(&g_ctx, 0);

    osal_task_create("acquire", task_acquire, &g_ctx, 256, 3);
    osal_task_create("communicate", task_communicate, &g_ctx, 256, 2);
    osal_task_create("display", task_display, &g_ctx, 256, 1);

    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, g_uart_rx, sizeof(g_uart_rx));

    vTaskStartScheduler();
    for (;;) {
    }
}
