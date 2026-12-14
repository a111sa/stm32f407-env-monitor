/**
 * @file    App/Src/sht30.c
 * @brief   SHT30 single-shot measurement and CRC8 validation.
 *
 * A measurement is triggered with a 16-bit command, then 6 bytes are read
 * (temperature + CRC, humidity + CRC). A CRC mismatch rejects the sample.
 */

#include "sht30.h"

/* CRC-8 for SHT3x: poly x^8+x^5+x^4+1 (0x31), init 0xFF, no reflection. */
uint8_t sht30_crc8(const uint8_t *data, size_t len)
{
    uint8_t crc = 0xFFu;

    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; ++bit) {
            crc = (crc & 0x80u) ? (uint8_t)((uint8_t)(crc << 1) ^ 0x31u)
                                : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

int sht30_parse(const uint8_t raw[6], float *temperature_c, float *humidity_pct)
{
    if (!raw || !temperature_c || !humidity_pct) {
        return -1;
    }
    if (sht30_crc8(&raw[0], 2) != raw[2] ||
        sht30_crc8(&raw[3], 2) != raw[5]) {
        return -2;
    }

    uint16_t t_raw = (uint16_t)((uint16_t)raw[0] << 8 | raw[1]);
    uint16_t h_raw = (uint16_t)((uint16_t)raw[3] << 8 | raw[4]);

    *temperature_c = -45.0f + 175.0f * (float)t_raw / 65535.0f;
    *humidity_pct = 100.0f * (float)h_raw / 65535.0f;
    return 0;
}
