/**
 * @file    App/Inc/app_tasks.h
 * @brief   Task orchestration and shared monitor context.
 *
 * Declares monitor_ctx_t (queues, offline cache, counters) and the three entry
 * points used by main.c. target_samples=0 runs forever; a finite value is used
 * by the host tests so the tasks terminate deterministically.
 *
 * @note    Changing queue capacity affects both the Keil and host builds.
 */

#ifndef APP_TASKS_H
#define APP_TASKS_H

#include "env_sample.h"
#include "offline_cache.h"
#include "osal.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MONITOR_SENTINEL 0xFFFFFFFFu

typedef struct {
    osal_queue_t sample_q;
    osal_queue_t display_q;
    offline_cache_t cache;
    volatile int network_up;
    uint32_t target_samples;
    uint32_t collected;
    uint32_t published;
    uint32_t displayed;
    uint32_t cached;
    uint32_t replayed;
} monitor_ctx_t;

void monitor_init(monitor_ctx_t *ctx, uint32_t target_samples);
void monitor_deinit(monitor_ctx_t *ctx);
void monitor_set_network(monitor_ctx_t *ctx, int up);
int  monitor_flush_cache(monitor_ctx_t *ctx);

void task_acquire(void *arg);
void task_communicate(void *arg);
void task_display(void *arg);

#ifdef __cplusplus
}
#endif

#endif /* APP_TASKS_H */
