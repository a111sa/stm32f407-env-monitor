# Architecture

```
USART1 DMA --IDLE--> uart_frame_feed() --CO2 payload--> task_acquire()
                                                          |
I2C1 --mutex--> SHT30 / BMP280 drivers -------------------+
                                                          v
                                                   sample queue
                                                /                 \
                                    task_communicate()        task_display()
                                       (MQTT / cache)          (local UI)
                                                \
                                     offline_cache_t (16 records)
```

## Layering

| Layer | Directory | Depends on |
| --- | --- | --- |
| MCU setup, IRQ, MSP | `Core/` | HAL, CMSIS |
| Tasks and drivers | `App/` | `Common/`, HAL |
| OS/CRC/ring buffer | `Common/` | FreeRTOS, CMSIS |
| Third party | `keil/ThirdParty/` (not tracked) | - |

`osal.h` is the seam between the two builds:

- host build: `projects/env-monitor` uses `osal_posix.c` (pthread);
- Keil build: `keil/env-monitor` uses `osal_freertos.c`.

Application files (`app_tasks.c`, `sht30.c`, `bmp280.c`, `uart_frame.c`,
`offline_cache.c`, `power_mode.c`, `crc32.c`, `ringbuf.c`) are shared logic
copied into both trees; keep them in sync when editing.
