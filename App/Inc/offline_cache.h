/**
 * @file    App/Inc/offline_cache.h
 * @brief   Bounded ring buffer for samples captured while offline.
 *
 * The cache is mutex-protected because the communication task is the only
 * producer and the flush path may be called from another context.
 */

#ifndef OFFLINE_CACHE_H
#define OFFLINE_CACHE_H

#include "env_sample.h"
#include "osal.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define OFFLINE_CACHE_CAP 16u

typedef struct {
    env_sample_t items[OFFLINE_CACHE_CAP];
    size_t head;
    size_t len;
    osal_mutex_t mutex;
} offline_cache_t;

void   offline_cache_init(offline_cache_t *c);
void   offline_cache_deinit(offline_cache_t *c);
int    offline_cache_push(offline_cache_t *c, const env_sample_t *s);
int    offline_cache_pop(offline_cache_t *c, env_sample_t *s);
size_t offline_cache_len(offline_cache_t *c);
void   offline_cache_clear(offline_cache_t *c);

#ifdef __cplusplus
}
#endif

#endif /* OFFLINE_CACHE_H */
