/**
 * @file    App/Inc/sht30.h
 * @brief   SHT30 temperature/humidity driver interface.
 *
 * Measurement commands are 16-bit; the driver verifies the CRC8 that follows
 * each 3-byte result before accepting a sample.
 */

#ifndef SHT30_H
#define SHT30_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* SHT30 high-repeatability measurement raw layout:
 * [T_MSB, T_LSB, T_CRC8, RH_MSB, RH_LSB, RH_CRC8] */
uint8_t sht30_crc8(const uint8_t *data, size_t len);
int     sht30_parse(const uint8_t raw[6], float *temperature_c, float *humidity_pct);

#ifdef __cplusplus
}
#endif

#endif /* SHT30_H */
