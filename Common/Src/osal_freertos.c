/**
 * @file    App/../Common/Src/osal_freertos.c
 * @brief   FreeRTOS implementation of the OS abstraction layer.
 *
 * Maps WAIT_FOREVER to portMAX_DELAY and wraps tasks/queues/mutexes in small
 * handles. Also supplies the idle-task memory and error hooks required by
 * FreeRTOSConfig.h.
 *
 * @note    INCLUDE_vTaskSuspend must stay enabled for portMAX_DELAY to block forever.
 */

#include "osal.h"

#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"

/* FreeRTOS implementation of the OS abstraction used by the host build.
 * WAIT_FOREVER is mapped to portMAX_DELAY; INCLUDE_vTaskSuspend must be 1. */
#ifndef INCLUDE_vTaskSuspend
#define INCLUDE_vTaskSuspend 1
#endif

typedef struct {
    TaskHandle_t handle;
} task_impl_t;

typedef struct {
    QueueHandle_t handle;
} queue_impl_t;

typedef struct {
    SemaphoreHandle_t handle;
} mutex_impl_t;

static TickType_t to_ticks(uint32_t timeout_ms)
{
    if (timeout_ms == OSAL_WAIT_FOREVER) {
        return portMAX_DELAY;
    }
    return pdMS_TO_TICKS(timeout_ms);
}

osal_task_t osal_task_create(const char *name, osal_task_fn fn, void *arg,
                             uint32_t stack_words, int priority)
{
    task_impl_t *impl = (task_impl_t *)pvPortMalloc(sizeof(*impl));
    TaskHandle_t handle = NULL;

    if (!impl) {
        return NULL;
    }
    if (xTaskCreate((TaskFunction_t)fn, name, (configSTACK_DEPTH_TYPE)stack_words,
                    arg, (UBaseType_t)priority, &handle) != pdPASS) {
        vPortFree(impl);
        return NULL;
    }
    impl->handle = handle;
    return impl;
}

void osal_task_join(osal_task_t task)
{
    task_impl_t *impl = (task_impl_t *)task;
    if (impl) {
        vTaskDelete(impl->handle);
        vPortFree(impl);
    }
}

void osal_delay_ms(uint32_t ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}

uint32_t osal_tick_ms(void)
{
    return (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
}

osal_queue_t osal_queue_create(size_t item_size, size_t capacity)
{
    queue_impl_t *impl = (queue_impl_t *)pvPortMalloc(sizeof(*impl));
    if (!impl) {
        return NULL;
    }
    impl->handle = xQueueCreate((UBaseType_t)capacity, (UBaseType_t)item_size);
    if (!impl->handle) {
        vPortFree(impl);
        return NULL;
    }
    return impl;
}

int osal_queue_send(osal_queue_t qh, const void *item, uint32_t timeout_ms)
{
    queue_impl_t *q = (queue_impl_t *)qh;
    return xQueueSend(q->handle, item, to_ticks(timeout_ms)) == pdTRUE
               ? OSAL_OK : OSAL_TIMEOUT;
}

int osal_queue_recv(osal_queue_t qh, void *item, uint32_t timeout_ms)
{
    queue_impl_t *q = (queue_impl_t *)qh;
    return xQueueReceive(q->handle, item, to_ticks(timeout_ms)) == pdTRUE
               ? OSAL_OK : OSAL_TIMEOUT;
}

size_t osal_queue_len(osal_queue_t qh)
{
    queue_impl_t *q = (queue_impl_t *)qh;
    return (size_t)uxQueueMessagesWaiting(q->handle);
}

void osal_queue_destroy(osal_queue_t qh)
{
    queue_impl_t *q = (queue_impl_t *)qh;
    if (q) {
        vQueueDelete(q->handle);
        vPortFree(q);
    }
}

osal_mutex_t osal_mutex_create(void)
{
    mutex_impl_t *impl = (mutex_impl_t *)pvPortMalloc(sizeof(*impl));
    if (!impl) {
        return NULL;
    }
    impl->handle = xSemaphoreCreateMutex();
    if (!impl->handle) {
        vPortFree(impl);
        return NULL;
    }
    return impl;
}

int osal_mutex_lock(osal_mutex_t mh, uint32_t timeout_ms)
{
    mutex_impl_t *m = (mutex_impl_t *)mh;
    return xSemaphoreTake(m->handle, to_ticks(timeout_ms)) == pdTRUE
               ? OSAL_OK : OSAL_TIMEOUT;
}

void osal_mutex_unlock(osal_mutex_t mh)
{
    mutex_impl_t *m = (mutex_impl_t *)mh;
    xSemaphoreGive(m->handle);
}

void osal_mutex_destroy(osal_mutex_t mh)
{
    mutex_impl_t *m = (mutex_impl_t *)mh;
    if (m) {
        vSemaphoreDelete(m->handle);
        vPortFree(m);
    }
}

/* FreeRTOS hooks required by FreeRTOSConfig.h.
 * Failures halt the node so that a watchdog reset can bring it back,
 * matching the behaviour of the host-simulation error path. */
void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t **ppxIdleTaskStackBuffer,
                                   uint32_t *pulIdleTaskStackSize)
{
    static StaticTask_t idle_tcb;
    static StackType_t idle_stack[configMINIMAL_STACK_SIZE];

    *ppxIdleTaskTCBBuffer = &idle_tcb;
    *ppxIdleTaskStackBuffer = idle_stack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;
    taskDISABLE_INTERRUPTS();
    for (;;) {
    }
}

void vApplicationMallocFailedHook(void)
{
    taskDISABLE_INTERRUPTS();
    for (;;) {
    }
}
