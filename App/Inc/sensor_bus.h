/**
 * @file    App/Inc/sensor_bus.h
 * @brief   Mutex-guarded access to the shared I2C1 bus.
 *
 * Both SHT30 and BMP280 sit on I2C1. All reads/writes must go through this
 * module so only one task owns the bus at a time.
 */

#ifndef SENSOR_BUS_H
#define SENSOR_BUS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Shared I2C1 bus: SHT30 (0x44) and BMP280 (0x76).
 * Every transaction is protected by a mutex so a mixed temperature/pressure
 * read cannot be interleaved by another task. The simulation counts any
 * overlapping transaction as a conflict. */

#define SHT30_I2C_ADDR  0x44u
#define BMP280_I2C_ADDR 0x76u

int      sensor_bus_init(void);
void     sensor_bus_deinit(void);
int      sensor_bus_read(uint8_t dev_addr, uint8_t reg, uint8_t *dst, size_t len);
int      sensor_bus_write(uint8_t dev_addr, const uint8_t *src, size_t len);
uint32_t sensor_bus_conflicts(void);
void     sensor_bus_reset_stats(void);

#ifdef __cplusplus
}
#endif

#endif /* SENSOR_BUS_H */
