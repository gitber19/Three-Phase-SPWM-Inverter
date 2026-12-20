# Stage 01: Complementary ePWM1 Pair Test (2 us Dead-Band)

## Purpose

Verify complementary `ePWM1A` (`GPIO0`) and `ePWM1B` (`GPIO1`) generation on the TI `LAUNCHXL-F28379D` at 5 kHz carrier frequency with a 2 us hardware dead-band (`100` counts at `50 MHz` TBCLK) prior to enabling the `BOOSTXL-DRV8305EVM` gate driver.

## Scope Verification (29 Jun & 1 Jul 2026)

- **Oscilloscope:** Agilent U1620A (note: on-screen clock shows `13 August 2117` — ignore; dated by capture files 29 Jun and 1 Jul 2026).
- **Measured:**
  - Complementary `ePWM1A` / `ePWM1B` transitions with dead-time (`media/2026-06-29_pwm/pwm_pair_complementary.jpg`).
  - Carrier period `Delta X = 200.00 us`, frequency `1/Delta X = 5.00 kHz` (`media/2026-06-29_pwm/pwm_5khz_cursor.jpg`).

> [!NOTE]
> No separate standalone `.c` file was archived for Stage 01; the same `initEPWM()` configuration (`PWM_PERIOD = 5000U`, `DEAD_BAND = 100U`, up-down counter mode) is carried forward in [`firmware/02_open_loop_spwm/pwm_code_three_phase.c`](../02_open_loop_spwm/pwm_code_three_phase.c).
