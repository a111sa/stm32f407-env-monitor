/**
 * @file    App/Src/bmp280.c
 * @brief   BMP280 compensation using Bosch integer algorithms.
 *
 * Calibration words are sign-extended from the sensor NVM. Temperature is
 * computed first because pressure compensation depends on fine temperature.
 * All shifts are applied to products, never to coefficients.
 */

#include "bmp280.h"

/* Bosch BMP280 datasheet compensation formulas (section 8.2), fixed point.
 * int64 intermediates are required to avoid overflow at 32-bit ADC values. */
int32_t bmp280_compensate_temperature(const bmp280_calib_t *c, int32_t adc_T)
{
    int64_t var1, var2, t;

    var1 = ((((int64_t)adc_T >> 3) - ((int64_t)c->dig_T1 << 1)) *
            (int64_t)c->dig_T2) >> 11;
    var2 = ((((((int64_t)adc_T >> 4) - (int64_t)c->dig_T1) *
              (((int64_t)adc_T >> 4) - (int64_t)c->dig_T1)) >> 12) *
            (int64_t)c->dig_T3) >> 14;
    t = var1 + var2;
    return (int32_t)t; /* t_fine */
}

uint32_t bmp280_compensate_pressure(const bmp280_calib_t *c, int32_t adc_P, int32_t t_fine)
{
    int64_t var1, var2, p;

    var1 = (int64_t)t_fine - 128000;
    var2 = var1 * var1 * (int64_t)c->dig_P6;
    var2 = var2 + ((var1 * (int64_t)c->dig_P5) << 17);
    var2 = var2 + (((int64_t)c->dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)c->dig_P3) >> 8) +
           ((var1 * (int64_t)c->dig_P2) << 12);
    var1 = ((((int64_t)1 << 47) + var1)) * ((int64_t)c->dig_P1) >> 33;
    if (var1 == 0) {
        return 0;
    }
    p = 1048576 - adc_P;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = ((int64_t)c->dig_P9 * (p >> 13) * (p >> 13)) >> 25;
    var2 = ((int64_t)c->dig_P8 * p) >> 19;
    p = ((p + var1 + var2) >> 8) + ((int64_t)c->dig_P7 << 4);
    return (uint32_t)p;
}

float bmp280_to_celsius(int32_t temp_scaled)
{
    return (float)temp_scaled / 5120.0f;
}

float bmp280_to_hpa(uint32_t press_scaled)
{
    return (float)press_scaled / 25600.0f;
}
