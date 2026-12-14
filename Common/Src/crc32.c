/**
 * @file    Common/Src/crc32.c
 * @brief   Incremental CRC-32 implementation.
 *
 * Exposed as an update-style API so streaming data does not need to be
 * buffered in its entirety.
 */

#include "crc32.h"

/* Bitwise reflected implementation: no global state, safe for concurrent use
 * and trivial to port to Cortex-M4 without a lookup table in RAM. */
uint32_t crc32_update(uint32_t crc, const uint8_t *data, size_t len)
{
    size_t i;
    int bit;

    for (i = 0; i < len; ++i) {
        crc ^= (uint32_t)data[i];
        for (bit = 0; bit < 8; ++bit) {
            uint32_t mask = (uint32_t)(-(int32_t)(crc & 1u));
            crc = (crc >> 1) ^ (0xEDB88320u & mask);
        }
    }
    return crc;
}

uint32_t crc32_finish(uint32_t crc)
{
    return crc ^ 0xFFFFFFFFu;
}

uint32_t crc32_calc(const uint8_t *data, size_t len)
{
    return crc32_finish(crc32_update(0xFFFFFFFFu, data, len));
}
