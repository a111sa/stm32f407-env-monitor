/**
 * @file    App/Src/uart_frame.c
 * @brief   Byte-wise frame state machine and DMA feed path.
 *
 * Four states: SOF -> LEN -> PAYLOAD -> CHECKSUM. Invalid length or checksum
 * increments bad_frames and resynchronises at the next 0xAA. uart_frame_feed()
 * pushes a DMA burst into a ring buffer, then drains it byte by byte.
 *
 * @note    On ring-buffer overflow the oldest byte is discarded to keep framing
 * aligned; this is preferable to dropping the newest byte.
 */

#include "uart_frame.h"

#include <string.h>

#define ST_SOF      0u
#define ST_LEN      1u
#define ST_PAYLOAD  2u
#define ST_CHECKSUM 3u

static uint8_t xor_bytes(const uint8_t *p, uint8_t n)
{
    uint8_t v = 0;
    for (uint8_t i = 0; i < n; ++i) {
        v ^= p[i];
    }
    return v;
}


/** Attach static RX storage and reset the parser before first use. */
void uart_frame_init(uart_frame_parser_t *p)
{
    ringbuf_init(&p->rx, p->rx_storage, sizeof(p->rx_storage));
    uart_frame_reset(p);
}


/** Discard partial frames and statistics. Use after a UART error or reinit. */
void uart_frame_reset(uart_frame_parser_t *p)
{
    p->partial_len = 0;
    p->expected_len = 0;
    p->state = ST_SOF;
    p->bad_frames = 0;
    ringbuf_clear(&p->rx);
}


/** Feed one byte into the SOF/LEN/PAYLOAD/CHECKSUM state machine.
 *  Returns 1 when a fully validated frame is written to out, 0 otherwise.
 *  Bad lengths and checksums increment bad_frames and resynchronise. */
int uart_frame_parse_byte(uart_frame_parser_t *p, uint8_t byte, uart_frame_t *out)
{
    int complete = 0;

    switch (p->state) {
    case ST_SOF:
        p->partial_len = 0;
        if (byte == 0xAAu) {
            p->state = ST_LEN;
        }
        break;

    case ST_LEN:
        if (byte == 0u || byte > UART_FRAME_MAX_PAYLOAD) {
            ++p->bad_frames;
            p->state = ST_SOF;
        } else {
            p->expected_len = byte;
            p->state = ST_PAYLOAD;
        }
        break;

    case ST_PAYLOAD:
        p->partial[p->partial_len++] = byte;
        if (p->partial_len == p->expected_len) {
            p->state = ST_CHECKSUM;
        }
        break;

    case ST_CHECKSUM:
        if (xor_bytes(p->partial, p->expected_len) == byte) {
            if (out) {
                out->len = p->expected_len;
                memcpy(out->data, p->partial, p->expected_len);
            }
            complete = 1;
        } else {
            ++p->bad_frames;
        }
        p->partial_len = 0;
        p->expected_len = 0;
        p->state = ST_SOF;
        break;

    default:
        p->state = ST_SOF;
        break;
    }
    return complete;
}

/* Models the sequence: DMA fills ring buffer -> IDLE callback calls this. */
size_t uart_frame_feed(uart_frame_parser_t *p, const uint8_t *bytes, size_t n,
                       uart_frame_t *outs, size_t out_cap)
{
    size_t found = 0;
    uint8_t byte;

    for (size_t i = 0; i < n; ++i) {
        if (!ringbuf_push(&p->rx, bytes[i])) {
            /* Hardware overflow: drop the oldest byte, keep synchronising. */
            ringbuf_pop(&p->rx, &byte);
            ringbuf_push(&p->rx, bytes[i]);
            ++p->bad_frames;
        }
    }
    while (ringbuf_pop(&p->rx, &byte)) {
        uart_frame_t frame;
        if (uart_frame_parse_byte(p, byte, &frame)) {
            if (outs && found < out_cap) {
                outs[found] = frame;
            }
            ++found;
        }
    }
    return found;
}

uint32_t uart_frame_bad_count(const uart_frame_parser_t *p)
{
    return p->bad_frames;
}
