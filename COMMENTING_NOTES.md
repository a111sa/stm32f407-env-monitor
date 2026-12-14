# Commenting pass and verification

This file records the documentation pass applied to the sources so that future
maintainers can understand and modify the project quickly.

## What was documented

- **File headers (every `.c` / `.h`, excluding vendored `ThirdParty/`)**: each
  file states its responsibility, the data flow it participates in, and a
  `@note` where a value or boundary is easy to change incorrectly.
- **Function-level contracts**: every public entry point documents its inputs,
  return code, and side effects. Examples: `uart_frame_feed()` explains that
  DMA bursts are buffered first and drained in order; `boot_jump_to_image()`
  lists the exact sequence (validate MSP, disable IRQ, stop SysTick, relocate
  VTOR); `boot_rollback()` states that the restored image stays on trial.
- **Configuration macros**: `FreeRTOSConfig.h` groups and explains the clock,
  scheduling, synchronisation, memory and interrupt-priority settings, and
  calls out the `INCLUDE_vTaskSuspend` dependency of `portMAX_DELAY`.
- **Compatibility code**: `uart_idle_compat.c` explains why it exists (this HAL
  revision lacks `HAL_UARTEx_ReceiveToIdle_DMA`) and how it maps IDLE+DMA onto
  the newer callback API.

## Constraints observed

1. All comments are pure ASCII. ARMCC 5.06 warns on non-ASCII source bytes,
   which would have broken the "no warnings" requirement.
2. No executable statement was changed. Only comments were inserted.
3. The Keil include paths and source references were left untouched, so the
   project structure remains identical.

## Verification after commenting

| Check | Result |
|---|---|
| Keil `env_monitor.uvprojx` | 0 Error(s), 0 Warning(s) |
| Keil `bootloader.uvprojx` | 0 Error(s), 0 Warning(s) |
| Keil `app.uvprojx` | 0 Error(s), 0 Warning(s) |
| Host unit tests | 19 cases, 108 assertions, 0 failures |
| Non-ASCII source lines | 0 |
| Files with a file header | 55 / 55 |

The three Keil targets were rebuilt from a clean copy of this standalone
repository, confirming that the vendored dependencies under `ThirdParty/` are
sufficient to build without the original monorepo.
