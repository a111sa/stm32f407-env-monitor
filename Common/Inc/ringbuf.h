/**
 * @file    Common/Inc/ringbuf.h
 * @brief   Byte ring-buffer API.
 *
 * Used by the UART frame parser and OTA packet staging. Returns false on
 * overflow so callers can decide whether to drop or overwrite.
 */

#ifndef RINGBUF_H
#define RINGBUF_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t *buf;
    size_t cap;
    size_t head;
    size_t tail;
    size_t len;
} ringbuf_t;

void    ringbuf_init(ringbuf_t *rb, uint8_t *storage, size_t cap);
size_t  ringbuf_write(ringbuf_t *rb, const uint8_t *src, size_t n);
size_t  ringbuf_read(ringbuf_t *rb, uint8_t *dst, size_t n);
int     ringbuf_push(ringbuf_t *rb, uint8_t byte);
int     ringbuf_pop(ringbuf_t *rb, uint8_t *byte);
size_t  ringbuf_len(const ringbuf_t *rb);
void    ringbuf_clear(ringbuf_t *rb);

#ifdef __cplusplus
}
#endif

#endif /* RINGBUF_H */
