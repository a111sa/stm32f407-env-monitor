# Environment monitor - Keil MDK project

Keil uVision5 project for the STM32F407VG environment monitoring node. The
portable application code is runtime-agnostic: the OS abstraction is mapped to
FreeRTOS here (pthread in the host test build), and the bus abstraction is
mapped to the STM32 HAL. This repository is self-contained: all dependencies
are under `ThirdParty/` so cloning it is enough to build.

## Directory layout

```
env-monitor/
├── MDK-ARM/            Keil project files (open env_monitor.uvprojx)
├── Core/
│   ├── Inc/            main.h, bsp.h, HAL config, FreeRTOSConfig.h, IRQ decls
│   └── Src/            main.c, bsp.c, interrupts, HAL MSP callbacks
├── App/
│   ├── Inc/            task orchestration and sensor/cache interfaces
│   └── Src/            tasks, sensor drivers, UART framing, cache, low power
├── Common/
│   ├── Inc/            osal.h, crc32.h, ringbuf.h
│   └── Src/            osal_freertos.c, crc32.c, ringbuf.c
├── ThirdParty/         FreeRTOS v10.5.1 and vendored CMSIS/HAL headers
├── Doc/                architecture notes
└── README.md
```

## Prerequisites

1. Keil MDK 5 with ARMCC 5.06 (the project is configured for ARMCC, not AC6).
2. Install `STM32F4xx_DFP` via Pack Installer. HAL/CMSIS **sources** are
   resolved from the Pack; their headers are vendored under
   `ThirdParty/ST/` so include paths stay portable.
3. FreeRTOS v10.5.1 sources are already present under
   `ThirdParty/FreeRTOS/Source/` (tasks.c, queue.c, list.c, heap_4.c and the
   RVDS/ARM_CM4F port). No manual download is needed.

The project expects the real-time configuration in `Core/Inc/FreeRTOSConfig.h`.
`INCLUDE_vTaskSuspend` is enabled so `portMAX_DELAY` works for queue and mutex
waits.

## Build and run

1. Open `MDK-ARM/env_monitor.uvprojx`.
2. Build (`F7`). Output: `MDK-ARM/Objects/env_monitor.hex`.
3. Flash to an STM32F407 board with SHT30 and BMP280 on I2C1 (PB6/PB7) and a
   UART CO2 sensor on USART1 (PA9/PA10, 115200 baud).

`monitor_init(&g_ctx, 0)` configures continuous acquisition. A finite count is
only used by the host simulation to terminate deterministically.

## Verification boundary

Compiled with ARMCC 5.06 update 6 and `STM32F4xx_DFP` 2.15.0: **0 Error(s),
0 Warning(s)**; output `Objects/env_monitor.hex` (Code 40338 bytes).
Host-only tests also pass (10 cases / 59 assertions / 0 failures). The
HAL version used here lacks `HAL_UARTEx_ReceiveToIdle_DMA()`; the equivalent
IDLE+DMA shim lives in `Core/Src/uart_idle_compat.c`. No board was attached,
so I2C addresses and the UART sensor wiring still need an on-target check.

## Hardware notes

- I2C1: 100 kHz, SHT30 at 0x44, BMP280 at 0x76.
- `sensor_bus.c` serialises both devices behind one mutex; `HAL_I2C_Mem_Read`
  is used for BMP280 and SHT30 measurement reads.
- USART1 RX uses the `HAL_UARTEx_ReceiveToIdle_DMA` API implemented by
  `uart_idle_compat.c` (DMA + IDLE); the callback forwards bytes into the
  incremental frame parser.
- `BSP_EnterStopMode()` arms the RTC wake-up timer, enters STOP and restores
  the system clock on wake.
