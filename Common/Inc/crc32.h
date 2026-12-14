/**
 * @file    Common/Inc/crc32.h
 * @brief   CRC-32 API used by firmware validation and the host tests.
 *
 * Polynomial 0xEDB88320 (reflected). The test vector "123456789" must yield
 * 0xCBF43926 in both C and the Python packaging tool.
 */

#ifndef CRC32_H
#define CRC32_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* CRC-32/ISO-HDLC (IEEE 802.3): poly=0xEDB88320, init=0xFFFFFFFF, xorout=0xFFFFFFFF */
uint32_t crc32_update(uint32_t crc, const uint8_t *data, size_t len);
uint32_t crc32_finish(uint32_t crc);
uint32_t crc32_calc(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* CRC32_H */
