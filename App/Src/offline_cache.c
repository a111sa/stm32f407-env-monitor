/**
 * @file    App/Src/offline_cache.c
 * @brief   Ring-buffer implementation of the offline sample cache.
 *
 * When full, the oldest record is overwritten so recent data is preserved.
 * Every public operation takes the mutex; pop() returns -1 when empty.
 */

#include "offline_cache.h"

#include <string.h>

void offline_cache_init(offline_cache_t *c)
{
    memset(c->items, 0, sizeof(c->items));
    c->head = 0;
    c->len = 0;
    c->mutex = osal_mutex_create();
}

void offline_cache_deinit(offline_cache_t *c)
{
    osal_mutex_destroy(c->mutex);
    c->mutex = NULL;
}


/** Append a sample. When full, overwrite the oldest record so fresh data
 *  is always available for the first replay after reconnecting. */
int offline_cache_push(offline_cache_t *c, const env_sample_t *s)
{
    if (!c || !s) {
        return -1;
    }

    osal_mutex_lock(c->mutex, OSAL_WAIT_FOREVER);
    /* Ring buffer full: overwrite the oldest record so fresh data wins. */
    if (c->len == OFFLINE_CACHE_CAP) {
        c->head = (c->head + 1) % OFFLINE_CACHE_CAP;
        --c->len;
    }
    size_t tail = (c->head + c->len) % OFFLINE_CACHE_CAP;
    c->items[tail] = *s;
    ++c->len;
    osal_mutex_unlock(c->mutex);
    return 0;
}


/** Remove the oldest sample. Returns -1 when the cache is empty. */
int offline_cache_pop(offline_cache_t *c, env_sample_t *s)
{
    if (!c || !s) {
        return -1;
    }

    osal_mutex_lock(c->mutex, OSAL_WAIT_FOREVER);
    if (c->len == 0) {
        osal_mutex_unlock(c->mutex);
        return -1;
    }
    *s = c->items[c->head];
    c->head = (c->head + 1) % OFFLINE_CACHE_CAP;
    --c->len;
    osal_mutex_unlock(c->mutex);
    return 0;
}

size_t offline_cache_len(offline_cache_t *c)
{
    osal_mutex_lock(c->mutex, OSAL_WAIT_FOREVER);
    size_t len = c->len;
    osal_mutex_unlock(c->mutex);
    return len;
}

void offline_cache_clear(offline_cache_t *c)
{
    osal_mutex_lock(c->mutex, OSAL_WAIT_FOREVER);
    c->head = 0;
    c->len = 0;
    osal_mutex_unlock(c->mutex);
}
