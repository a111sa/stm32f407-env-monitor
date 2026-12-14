/**
 * @file    App/Inc/env_sample.h
 * @brief   Canonical sample record shared by all tasks.
 *
 * One env_sample_t flows from acquisition to both the communication queue and the display
 * queue. MONITOR_SENTINEL terminates consumers in the host simulation.
 */

#ifndef ENV_SAMPLE_H
#define ENV_SAMPLE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t seq;
    uint32_t ts_ms;
    float temperature_c;
    float humidity_pct;
    float pressure_hpa;
    uint16_t co2_ppm;
} env_sample_t;

#ifdef __cplusplus
}
#endif

#endif /* ENV_SAMPLE_H */
