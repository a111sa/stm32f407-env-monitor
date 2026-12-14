/**
 * @file    App/Src/sensor_bus.c
 * @brief   HAL I2C implementation of the shared bus.
 *
 * The mutex is the same OSAL primitive used by the host simulation.
 * g_conflicts counts attempts that found the bus busy and is only a
 * diagnostic: correctness is provided by the mutex, not by this counter.
 *
 * @note    HAL_I2C_Mem_Read uses a fixed 100 ms timeout; tune it for your bus speed.
 */

#include "sensor_bus.h"

#include "main.h"
#include "osal.h"

/* Keil/HAL implementation of the shared I2C1 bus. The mutex is the same
 * primitive used by the host simulation, so application logic is unchanged. */
static osal_mutex_t g_bus_mutex;
static volatile int g_busy;
static uint32_t g_conflicts;

int sensor_bus_init(void)
{
    g_bus_mutex = osal_mutex_create();
    g_busy = 0;
    g_conflicts = 0;
    return g_bus_mutex ? 0 : -1;
}

void sensor_bus_deinit(void)
{
    osal_mutex_destroy(g_bus_mutex);
    g_bus_mutex = NULL;
}


/** Read len bytes from reg on a 7-bit I2C address (shifted left for HAL).
 *  Returns 0 on success, -2 on HAL timeout/error. */
int sensor_bus_read(uint8_t dev_addr, uint8_t reg, uint8_t *dst, size_t len)
{
    HAL_StatusTypeDef hal_status;

    if (!dst || len == 0) {
        return -1;
    }

    osal_mutex_lock(g_bus_mutex, OSAL_WAIT_FOREVER);
    if (g_busy) {
        ++g_conflicts;
    }
    g_busy = 1;
    hal_status = HAL_I2C_Mem_Read(&hi2c1, (uint16_t)(dev_addr << 1), reg,
                                  I2C_MEMADD_SIZE_8BIT, dst, (uint16_t)len, 100);
    g_busy = 0;
    osal_mutex_unlock(g_bus_mutex);
    return hal_status == HAL_OK ? 0 : -2;
}


/** Write src[0] as the register address followed by len-1 payload bytes.
 *  The caller must include the register byte in the buffer. */
int sensor_bus_write(uint8_t dev_addr, const uint8_t *src, size_t len)
{
    HAL_StatusTypeDef hal_status;

    if (!src || len == 0) {
        return -1;
    }

    osal_mutex_lock(g_bus_mutex, OSAL_WAIT_FOREVER);
    if (g_busy) {
        ++g_conflicts;
    }
    g_busy = 1;
    hal_status = HAL_I2C_Mem_Write(&hi2c1, (uint16_t)(dev_addr << 1), src[0],
                                   I2C_MEMADD_SIZE_8BIT,
                                   (uint8_t *)src + 1, (uint16_t)(len - 1), 100);
    g_busy = 0;
    osal_mutex_unlock(g_bus_mutex);
    return hal_status == HAL_OK ? 0 : -2;
}


/** Diagnostic counter: number of times the busy flag was observed.
 *  Mutual exclusion itself is guaranteed by the mutex, not by this flag. */
uint32_t sensor_bus_conflicts(void)
{
    return g_conflicts;
}

void sensor_bus_reset_stats(void)
{
    g_conflicts = 0;
}
