/**
 * @file    App/Inc/bmp280.h
 * @brief   BMP280 barometer driver interface.
 *
 * Exposes the Bosch fixed-point compensation state (dig_T1..P9) and the
 * temperature/pressure read API used by the acquisition task.
 */

#ifndef BMP280_H
#define BMP280_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint16_t dig_T1;
    int16_t dig_T2, dig_T3;
    uint16_t dig_P1;
    int16_t dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9;
} bmp280_calib_t;

int32_t  bmp280_compensate_temperature(const bmp280_calib_t *c, int32_t adc_T);
uint32_t bmp280_compensate_pressure(const bmp280_calib_t *c, int32_t adc_P, int32_t t_fine);
float    bmp280_to_celsius(int32_t temp_scaled);
float    bmp280_to_hpa(uint32_t press_scaled);

#ifdef __cplusplus
}
#endif

#endif /* BMP280_H */
