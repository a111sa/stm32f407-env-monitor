/**
 * @file    App/Inc/uart_frame.h
 * @brief   Incremental parser for variable-length UART frames.
 *
 * Frame format: 0xAA | length | payload | XOR checksum. The parser is reentrant
 * across DMA chunks: state and partial bytes live in uart_frame_parser_t.
 *
 * @note    UART_FRAME_MAX_PAYLOAD bounds the static partial buffer; raise it only with
 * a matching change in the host tests.
 */

#ifndef UART_FRAME_H
#define UART_FRAME_H

#include "ringbuf.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* CO2 sensor protocol (UART, 115200 8N1):
 *   SOF(0xAA) | LEN(1..8) | PAYLOAD[LEN] | XOR(payload)
 * DMA writes into a ring buffer; the UART IDLE interrupt drains it into this
 * incremental parser, so frames of arbitrary length are handled without
 * fixed-size blocking reads. */

#define UART_FRAME_MAX_PAYLOAD 8u
#define UART_RX_RING_SIZE     64u

typedef struct {
    uint8_t len;
    uint8_t data[UART_FRAME_MAX_PAYLOAD];
} uart_frame_t;

typedef struct {
    ringbuf_t rx;
    uint8_t rx_storage[UART_RX_RING_SIZE];
    uint8_t partial[UART_FRAME_MAX_PAYLOAD];
    uint8_t partial_len;
    uint8_t expected_len;
    uint8_t state; /* 0=SOF, 1=LEN, 2=PAYLOAD, 3=CHECKSUM */
    uint32_t bad_frames;
} uart_frame_parser_t;

void   uart_frame_init(uart_frame_parser_t *p);
void   uart_frame_reset(uart_frame_parser_t *p);
int    uart_frame_parse_byte(uart_frame_parser_t *p, uint8_t byte, uart_frame_t *out);
size_t uart_frame_feed(uart_frame_parser_t *p, const uint8_t *bytes, size_t n,
                       uart_frame_t *outs, size_t out_cap);
uint32_t uart_frame_bad_count(const uart_frame_parser_t *p);

#ifdef __cplusplus
}
#endif

#endif /* UART_FRAME_H */
