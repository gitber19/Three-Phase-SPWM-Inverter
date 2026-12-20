# 20-Step Bench Test Plan

Verify **Steps 1–14** before ever setting `EN_GATE` high on the `BOOSTXL-DRV8305EVM`.

| Step | Stage | Check / Procedure | Pass Criterion | Status | Proof |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | Continuity & Pins | Verify star ground between LaunchPad `GND`, DRV8305 `GND`, encoder `GND`, and 24 V supply `GND` (power off). | `< 1 ohm` between all grounds | To do | |
| 2 | Continuity & Pins | Confirm `EN_GATE`, `nFAULT`, and `SPI` (`CLK`, `SCS`, `SDI`, `SDO`) physical routing against `docs/pin-map.md`. | Zero ambiguity; conflicts resolved | To do | |
| 3 | Power Rails | Power LaunchPad via USB (motor supply OFF); measure `3.3 V` (`J1-1`) and `5 V` (`J3-2`) rails. | `3.3 V +/- 5%`, `5.0 V +/- 5%`, no shorts | To do | |
| 4 | Stage 01 PWM | Flash `01_pwm_test` to RAM; probe `GPIO0` (`ePWM1A`) and `GPIO1` (`ePWM1B`) with `EN_GATE = 0`. | Complementary 5.00 kHz (`200.0 us`) | Done | `media/2026-06-29_pwm/pwm_5khz_cursor.jpg` |
| 5 | Stage 01 PWM | Zoom into rising/falling edges on `GPIO0` / `GPIO1` to measure hardware dead-time. | `2.0 us` non-overlap (`DEAD_BAND = 100`) | Done | `media/2026-06-29_pwm/pwm_pair_complementary.jpg` |
| 6 | Stage 02 SPWM | Flash `02_open_loop_spwm` to RAM with `EN_GATE = 0`; probe `ePWM1A/B`. | `4.9999 kHz`, `3.29 V` logic swing | Done | `media/2026-07-08_spwm/spwm_duty_stats.jpg` |
| 7 | Stage 02 SPWM | Measure duty-cycle sweep at `MOD_INDEX = 0.80`, `SINE_FREQ = 3.333 Hz`. | Duty swings ~`9.7%` to `87.2%` | Done | `media/2026-07-08_spwm/spwm_duty_stats.jpg` |
| 8 | Stage 02 SPWM | Check phase-to-phase offset across `ePWM1A`, `ePWM2A`, `ePWM3A`. | `120 deg` phase shift | Partially verified | |
| 9 | Signal Integrity | Re-measure PWM edges using a short oscilloscope ground spring. | Ringing well below `3.6 V` | To do (ringing `4.32 V` seen) | `media/2026-07-08_spwm/spwm_deadtime_glitch.jpg` |
| 10 | Duty Polarity | Verify `CMPA` up/down Action Qualifier direction vs desired duty polarity. | Duty increases with `dutyA` | To do (inverted) | |
| 11 | Gate Driver | Lower `MOD_INDEX` default (e.g. `0.10`) and add V/f ramp before enabling `EN_GATE`. | Safe low-voltage startup | To do | |
| 12 | Gate Driver | Verify `nFAULT` (`GPIO53` / `GPIO32` TBD) trips PWM outputs off and pulls `EN_GATE` low. | Immediate Hi-Z on fault | To do | |
| 13 | Gate Driver | Enable 24 V supply with `<= 1 A` current limit, motor disconnected; toggle `EN_GATE` high. | `PVDD = 24 V`, idle current nominal, no `nFAULT` | To do | |
| 14 | Gate Driver | Probe `MOTA`, `MOTB`, `MOTC` unloaded with low `MOD_INDEX` SPWM. | Balanced 3-phase switching at 24 V | To do | |
| 15 | Feedback | Read Hall A/B/C (`GPIO40/41/42`) while rotating shaft by hand. | 6 valid Hall states per electrical rev | To do | |
| 16 | Feedback | Read `eQEP1` (`GPIO20/21/23`) counts and index pulse while rotating shaft by hand. | `4000 CPR` monotonic count + index | To do | |
| 17 | First Spin | Connect motor phases; spin open-loop at low `MOD_INDEX` under `2-3 A` supply limit. | Smooth rotation, no overcurrent | To do | |
| 18 | Closed-Loop | Enable PI speed loop using Hall/eQEP velocity feedback. | Tracks speed setpoint without oscillation | To do | |
| 19 | Torque & Regen | Enable current-sense ADC (`ADCA0`/`ADCB0`) and test torque / regen braking modes. | Bounded phase currents, controlled bus rise | To do | |
| 20 | RTOS & Telemetry | Integrate RTOS task scheduling and real-time telemetry logging. | Deterministic 5 kHz control loop | To do | |
