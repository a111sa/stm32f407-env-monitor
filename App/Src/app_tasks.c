/**
 * @file    App/Src/app_tasks.c
 * @brief    Acquisition / communication / display tasks.
 *
 * Acquisition reads both sensors behind the I2C mutex and fans each sample out
 * to two queues, so a slow display never blocks publishing. Communication
 * publishes online or caches offline; display counts received samples.
 *
 * @note    The numeric sensor fields are deterministic placeholders. Replace the reads
 * with decoded sensor values when wiring real hardware.
 */

#include "app_tasks.h"

#include "sensor_bus.h"

#include <string.h>

#define MONITOR_QUEUE_CAP 32u


/** Initialise the two sample queues, the offline cache and the context.
 *  Call once before creating tasks; queues hold MONITOR_QUEUE_CAP samples. */
void monitor_init(monitor_ctx_t *ctx, uint32_t target_samples)
{
    memset(ctx, 0, sizeof(*ctx));
    ctx->sample_q = osal_queue_create(sizeof(env_sample_t), MONITOR_QUEUE_CAP);
    ctx->display_q = osal_queue_create(sizeof(env_sample_t), MONITOR_QUEUE_CAP);
    offline_cache_init(&ctx->cache);
    ctx->network_up = 1;
    ctx->target_samples = target_samples;
}


/** Release queues and cache. Only used by the host test teardown. */
void monitor_deinit(monitor_ctx_t *ctx)
{
    offline_cache_deinit(&ctx->cache);
    osal_queue_destroy(ctx->sample_q);
    osal_queue_destroy(ctx->display_q);
}


/** Update the link state used by the communication task to choose
 *  publish vs. cache. On MCU this is driven by the MQTT connection callback. */
void monitor_set_network(monitor_ctx_t *ctx, int up)
{
    ctx->network_up = up ? 1 : 0;
}


/** Replay cached samples once the network is back. Returns -1 while offline. */
int monitor_flush_cache(monitor_ctx_t *ctx)
{
    env_sample_t sample;

    if (!ctx->network_up) {
        return -1;
    }
    while (offline_cache_pop(&ctx->cache, &sample) == 0) {
        ++ctx->published;
        ++ctx->replayed;
    }
    return 0;
}

/* Acquisition task: reads sensors behind the I2C mutex, fans out to the
 * communication and display queues so no consumer blocks another. */
void task_acquire(void *arg)
{
    monitor_ctx_t *ctx = (monitor_ctx_t *)arg;
    uint8_t scratch[8];

    uint32_t i = 0;
    for (;;) {
        ++i;
        env_sample_t sample;
        memset(&sample, 0, sizeof(sample));

        sensor_bus_read(SHT30_I2C_ADDR, 0x00, scratch, 6);
        sensor_bus_read(BMP280_I2C_ADDR, 0xF7, scratch, 6);

        sample.seq = i;
        sample.ts_ms = osal_tick_ms();
        sample.temperature_c = 25.0f + (float)(i % 10) * 0.1f;
        sample.humidity_pct = 50.0f;
        sample.pressure_hpa = 1013.25f;
        sample.co2_ppm = (uint16_t)(600u + i);

        osal_queue_send(ctx->sample_q, &sample, OSAL_WAIT_FOREVER);
        osal_queue_send(ctx->display_q, &sample, OSAL_WAIT_FOREVER);
        ++ctx->collected;

        /* target_samples == 0 means a permanently running device.
         * A finite count is used by the host tests to stop deterministically. */
        if (ctx->target_samples != 0 && i >= ctx->target_samples) {
            break;
        }
        osal_delay_ms(1);
    }

    if (ctx->target_samples != 0) {
        env_sample_t sentinel;
        memset(&sentinel, 0, sizeof(sentinel));
        sentinel.seq = MONITOR_SENTINEL;
        osal_queue_send(ctx->sample_q, &sentinel, OSAL_WAIT_FOREVER);
        osal_queue_send(ctx->display_q, &sentinel, OSAL_WAIT_FOREVER);
    }
}


/** Publish online samples or append them to the offline cache.
 *  A 200 ms receive timeout lets the task observe network state changes. */
void task_communicate(void *arg)
{
    monitor_ctx_t *ctx = (monitor_ctx_t *)arg;
    env_sample_t sample;

    for (;;) {
        if (osal_queue_recv(ctx->sample_q, &sample, 200) != OSAL_OK) {
            continue;
        }
        if (sample.seq == MONITOR_SENTINEL) {
            break;
        }
        if (ctx->network_up) {
            ++ctx->published; /* MQTT publish */
        } else {
            offline_cache_push(&ctx->cache, &sample);
            ++ctx->cached;
        }
    }
}


/** Consumer for the display queue. Counts samples; a board build would
 *  update an OLED/LCD here without touching the acquisition path. */
void task_display(void *arg)
{
    monitor_ctx_t *ctx = (monitor_ctx_t *)arg;
    env_sample_t sample;

    for (;;) {
        if (osal_queue_recv(ctx->display_q, &sample, 200) != OSAL_OK) {
            continue;
        }
        if (sample.seq == MONITOR_SENTINEL) {
            break;
        }
        ++ctx->displayed;
    }
}
