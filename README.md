# MultiMode BLDC Drive

Real-time multi-mode BLDC motor controller on TI C2000 F28379D with a DRV8305
gate driver: open-loop, closed-loop speed, torque, efficiency and regenerative
braking under an RTOS, with telemetry for data analysis.

![system overview](docs/wiring/wiring_overall.png)

## Status

| Stage | What | Status | Proof |
|---|---|---|---|
| 01 | Complementary PWM + dead-time | Done | [media/2026-06-29_pwm/](media/2026-06-29_pwm/) |
| 02 | Open-loop sine PWM (3.33 Hz) | Done, motor not yet enabled | [media/2026-07-08_spwm/](media/2026-07-08_spwm/) |
| 03 | Hall / encoder feedback | Planned | |
| 04 | Closed-loop speed | Planned | |
| 05 | Torque control | Planned | |
| 06 | Efficiency + regenerative braking | Planned | |
| 07 | RTOS integration | Planned | |
| 08 | Telemetry + analysis | Planned | |

## Hardware

- TI LAUNCHXL-F28379D (TMS320F28379D, 200 MHz)
- TI BOOSTXL-DRV8305EVM gate driver
- Teknic M-2310P-LN-04K BLDC motor, 24 V, 7.1 A continuous, 6000 rpm
- 24 V DC supply with current limit (5 A or more)

![Motor nameplate](media/2026-06-24_hardware/hardware_motor_label.jpg)

## How it works

Three ePWM modules (`ePWM1`, `ePWM2`, `ePWM3`) operate in up-down count mode at a `50 MHz` time-base clock (`PWM_PERIOD = 5000`) to generate a `5 kHz` carrier across three complementary output pairs (`GPIO0`–`GPIO5`). Hardware dead-band (`DEAD_BAND = 100`, `2 us`) is inserted on both rising and falling edges to prevent inverter shoot-through. An interrupt triggered at `ePWM1` counter zero updates all three compare values (`CMPA`) with sine references `120` degrees apart at `3.333 Hz`. Future stages will add Hall/eQEP feedback, PI speed/torque loops, regenerative braking, and RTOS task scheduling.

## Results so far

- Carrier `4.9999 kHz`, period `200.0 us` (Yokogawa, `2026-07-08`)
- Logic amplitude `3.29 V`; duty swing `9.7%` to `87.2%` at `MOD_INDEX 0.8`
- Complementary outputs with `2 us` dead-time at `5.00 kHz` (Agilent U1620A, `2026-06-29` / `2026-07-01`)
- Known issues: edge ringing up to `4.32 V`; duty direction inverted; `EN_GATE` pin conflict (`GPIO19` vs `GPIO50` vs `GPIO22`)

![PWM stats](media/2026-07-08_spwm/spwm_duty_stats.jpg)
![Complementary PWM pair](media/2026-06-29_pwm/pwm_pair_complementary.jpg)

## Wiring and pin map

See [`docs/pin-map.md`](docs/pin-map.md) (single source of truth) and [`docs/wiring/`](docs/wiring/).

## Build and run

1. Install Code Composer Studio (CCS) and TI C2000Ware.
2. Import [`firmware/02_open_loop_spwm/`](firmware/02_open_loop_spwm/) as a CCS project and link against TI `driverlib` / `device.h` from your local C2000Ware installation.
3. Use [`firmware/linker/2837x_RAM_lnk.cmd`](firmware/linker/2837x_RAM_lnk.cmd) for RAM debugging.
4. Verify steps 1–14 of [`docs/test-plan.md`](docs/test-plan.md) **BEFORE** setting `EN_GATE` high.

## Safety

This drives a motor from 24 V. Use a current-limited supply, start at very low modulation, keep the shaft clear, and stop on any fault. **Never enable `EN_GATE` at `MOD_INDEX 0.8`** (stage 02 was scope-tested only with `EN_GATE` held low).

## Roadmap

- `03_hall_encoder` — Read Hall A/B/C and eQEP1 (`4000 CPR`) rotor position/speed feedback
- `04_closed_loop` — PI closed-loop speed control
- `05_torque` — Current-sense ADC (`ADCA0`/`ADCB0`) and torque control
- `06_efficiency_regen` — Efficiency characterization and regenerative braking
- `07_rtos` — Real-time OS task scheduling and telemetry pipeline

## Dev log

[`docs/DEVLOG.md`](docs/DEVLOG.md)

## License

MIT. TI-derived files keep their original license headers.
