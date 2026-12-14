/**
 * @file    Common/Src/ringbuf.c
 * @brief   Single buffer implementation shared by both projects.
 *
 * The buffer keeps head/len rather than head/tail so the full and empty
 * states are unambiguous.
 */

#include "ringbuf.h"

#include <string.h>

void ringbuf_init(ringbuf_t *rb, uint8_t *storage, size_t cap)
{
    rb->buf = storage;
    rb->cap = cap;
    rb->head = 0;
    rb->tail = 0;
    rb->len = 0;
}

size_t ringbuf_write(ringbuf_t *rb, const uint8_t *src, size_t n)
{
    size_t written = 0;

    while (written < n && rb->len < rb->cap) {
        rb->buf[rb->head] = src[written];
        rb->head = (rb->head + 1) % rb->cap;
        rb->len++;
        written++;
    }
    return written; /* may be < n: caller detects overflow explicitly */
}

size_t ringbuf_read(ringbuf_t *rb, uint8_t *dst, size_t n)
{
    size_t read = 0;

    while (read < n && rb->len > 0) {
        dst[read] = rb->buf[rb->tail];
        rb->tail = (rb->tail + 1) % rb->cap;
        rb->len--;
        read++;
    }
    return read;
}

int ringbuf_push(ringbuf_t *rb, uint8_t byte)
{
    return ringbuf_write(rb, &byte, 1) == 1;
}

int ringbuf_pop(ringbuf_t *rb, uint8_t *byte)
{
    return ringbuf_read(rb, byte, 1) == 1;
}

size_t ringbuf_len(const ringbuf_t *rb)
{
    return rb->len;
}

void ringbuf_clear(ringbuf_t *rb)
{
    rb->head = rb->tail = rb->len = 0;
}
