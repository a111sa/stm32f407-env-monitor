/**
 * @file    Common/Inc/osal.h
 * @brief   OS abstraction layer: FreeRTOS on MCU, pthread on host.
 *
 * This header is the single seam between the Keil build and the PC test
 * build. Keep the API small and identical in both implementations.
 */

#ifndef OSAL_H
#define OSAL_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* OS abstraction layer.
 * Simulation build maps these to pthread; the STM32 build maps 1:1 to
 * FreeRTOS primitives (xTaskCreate, xQueueSend, xSemaphoreTake, ...). */

typedef void *osal_task_t;
typedef void *osal_queue_t;
typedef void *osal_mutex_t;
typedef void (*osal_task_fn)(void *arg);

#define OSAL_OK          0
#define OSAL_TIMEOUT    -1
#define OSAL_ERROR      -2
#define OSAL_WAIT_FOREVER 0xFFFFFFFFu

osal_task_t osal_task_create(const char *name, osal_task_fn fn, void *arg,
                             uint32_t stack_words, int priority);
void        osal_task_join(osal_task_t task);

void        osal_delay_ms(uint32_t ms);
uint32_t    osal_tick_ms(void);

osal_queue_t osal_queue_create(size_t item_size, size_t capacity);
int         osal_queue_send(osal_queue_t q, const void *item, uint32_t timeout_ms);
int         osal_queue_recv(osal_queue_t q, void *item, uint32_t timeout_ms);
size_t      osal_queue_len(osal_queue_t q);
void        osal_queue_destroy(osal_queue_t q);

osal_mutex_t osal_mutex_create(void);
int          osal_mutex_lock(osal_mutex_t m, uint32_t timeout_ms);
void         osal_mutex_unlock(osal_mutex_t m);
void         osal_mutex_destroy(osal_mutex_t m);

#ifdef __cplusplus
}
#endif

#endif /* OSAL_H */
