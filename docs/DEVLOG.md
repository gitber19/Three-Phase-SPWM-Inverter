# Development Log (DEVLOG)

All dates below are taken from the original bench evidence files (photos, scope captures, and video filenames). The Agilent U1620A on-screen date (`13 August 2117`) is an unconfigured instrument clock and is ignored.

## 2026-06-24
- **Did:** Documented core hardware components (Teknic `M-2310P-LN-04K` BLDC motor, `DUALSHIELD` motor cable, and bench test boards in chamber).
- **Measured:** Motor nameplate rated at `24 V`, `7.1 A` continuous, `6000 rpm`, `4.6 V/krpm` (`media/2026-06-24_hardware/hardware_motor_label.jpg`).
- **Problem found:** Motor cable shield and connector pinout required manual tracing before mating to DRV8305EVM.
- **Next:** Assemble J4/J10 harness and trace LaunchPad-to-DRV8305 signal routing.

## 2026-06-26
- **Did:** Wired `LAUNCHXL-F28379D` to `BOOSTXL-DRV8305EVM` and `M-2310P-LN-04K` harness (`J4`, `J10`, white Molex connector) and recorded handwritten pin routing sheet.
- **Measured:** Physical continuity and bench layout documented (`media/2026-06-26_wiring/bench_overview.jpg`, `harness_j4_j10.jpg`, `harness_molex_connector.jpg`, `hardware_launchpad_drv8305.jpg`, `docs/wiring/pin_map_handwritten.jpg`).
- **Problem found:** `EN_GATE`, `nFAULT`, `SPI`, `Hall`, and `eQEP` pin assignments conflict between the schematic diagrams (`GPIO50` for `EN_GATE`), handwritten bench notes (`GPIO22`), and firmware (`GPIO19`).
- **Next:** Keep `EN_GATE` disabled and verify ePWM1 complementary outputs on oscilloscope.

## 2026-06-29
- **Did:** Tested Stage 01 complementary `ePWM1A` (`GPIO0`) and `ePWM1B` (`GPIO1`) generation with 2 us dead-band (`PWM_PERIOD = 5000`, `DEAD_BAND = 100` at 50 MHz TBCLK).
- **Measured:** Complementary switching edges with non-overlap dead-time captured on Agilent U1620A (`media/2026-06-29_pwm/pwm_pair_complementary.jpg`).
- **Problem found:** Agilent U1620A internal clock reads `13 August 2117` (incorrect); standalone Stage 01 `.c` file was not separately archived.
- **Next:** Measure exact carrier period and frequency with scope cursors.

## 2026-07-01
- **Did:** Verified 5 kHz carrier frequency on Agilent U1620A and recorded scope video (`20260701_161137.mp4` -> `media/2026-06-29_pwm/pwm_5khz_capture.mp4`).
- **Measured:** `Delta X = 200.00 us`, `1/Delta X = 5.00 kHz` (`media/2026-06-29_pwm/pwm_5khz_cursor.jpg`).
- **Problem found:** None on carrier frequency; gate driver kept disabled (`EN_GATE = 0`).
- **Next:** Expand `initEPWM()` to three-phase SPWM (`ePWM1/2/3`) with 120-degree phase shift.

## 2026-07-08
- **Did:** Ran Stage 02 three-phase open-loop SPWM (`pwm_code_three_phase.c`) at `SINE_FREQ = 3.333 Hz`, `MOD_INDEX = 0.80` with `EN_GATE = 0`, and captured Yokogawa scope measurements at `19:52` and `20:24`.
- **Measured:** Carrier `4.999943 kHz` (`200.002 us` period), mean logic amplitude `3.29042 V`, duty cycle swing `9.7%` to `87.2%` (`media/2026-07-08_spwm/spwm_duty_stats.jpg`).
- **Problem found:**
  1. Edge ringing up to `4.32 V` max (`5.38 V` peak-to-peak) observed (`media/2026-07-08_spwm/spwm_deadtime_glitch.jpg`), likely from long scope ground lead.
  2. Duty direction is inverted relative to standard AQ convention.
  3. `MOD_INDEX = 0.80` is unsafe for enabling `EN_GATE` without a low-modulation V/f ramp.
  4. **Scope videos (8 Jul):** 4 scope videos referenced in the project plan were not provided in `_inputs/` — **not committed**.
- **Next:** Resolve `EN_GATE`/`nFAULT`/`SPI` pin conflicts on bench (`docs/pin-map.md`), re-measure edges with a short ground spring, and test `fix/known-issues` fixes before enabling `EN_GATE`.
