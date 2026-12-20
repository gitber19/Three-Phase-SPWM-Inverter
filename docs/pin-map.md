# Pin Map (Single Source of Truth)

Target: **TI LAUNCHXL-F28379D** (TMS320F28379D) <-> **BOOSTXL-DRV8305EVM** <-> **Teknic M-2310P-LN-04K**.

> [!WARNING]
> Several control, SPI, and feedback pins have conflicts between the firmware, wiring diagrams, and the handwritten bench routing sheet. All conflicting or unverified pins are marked **`UNVERIFIED - confirm on bench`** below and must be verified with a multimeter/continuity check before enabling `EN_GATE`.

## 1. PWM Outputs (Verified on Scope)

| Signal | LaunchPad GPIO | DRV8305EVM Pin | Status | Proof |
| :--- | :--- | :--- | :--- | :--- |
| Phase A High | `GPIO0` (`ePWM1A`) | `INHA` | Scope-verified (5 kHz) | `media/2026-06-29_pwm/` |
| Phase A Low | `GPIO1` (`ePWM1B`) | `INLA` | Scope-verified (2 us dead-band) | `media/2026-06-29_pwm/` |
| Phase B High | `GPIO2` (`ePWM2A`) | `INHB` | Configured in Stage 02 code | `firmware/02_open_loop_spwm/` |
| Phase B Low | `GPIO3` (`ePWM2B`) | `INLB` | Configured in Stage 02 code | `firmware/02_open_loop_spwm/` |
| Phase C High | `GPIO4` (`ePWM3A`) | `INHC` | Configured in Stage 02 code | `firmware/02_open_loop_spwm/` |
| Phase C Low | `GPIO5` (`ePWM3B`) | `INLC` | Configured in Stage 02 code | `firmware/02_open_loop_spwm/` |

## 2. Gate Control, Fault & SPI (Conflicts / Unverified)

| Signal | Firmware (`02_open_loop_spwm`) | Diagram (`wiring_signals.png`) | Handwritten Sheet (`pin_map_handwritten.jpg`) | Status |
| :--- | :--- | :--- | :--- | :--- |
| `EN_GATE` | `GPIO19` | `GPIO50` | `GPIO-50 -> GPIO-22` | **UNVERIFIED - confirm on bench** |
| `nFAULT` | Not configured | `GPIO53` | `GPIO-53 -> GPIO 32` | **UNVERIFIED - confirm on bench** |
| `SPICLKA` (CLK) | Not configured | `GPIO16` | Not listed | **UNVERIFIED - confirm on bench** |
| `SPISTEA` (SCS) | Not configured | `GPIO17` | `GPIO-17 -> GPIO 24` | **UNVERIFIED - confirm on bench** |
| `SPIMOSIA` (SDI) | Not configured | `GPIO18` | Not listed | **UNVERIFIED - confirm on bench** |
| `SPISOMIA` (SDO) | `GPIO19` (conflicts with `EN_GATE` in code) | `GPIO19` | Not listed | **UNVERIFIED - confirm on bench** |

## 3. Current Sense (ADC)

| Signal | Diagram (`wiring_signals.png`) | Handwritten Sheet (`pin_map_handwritten.jpg`) | Status |
| :--- | :--- | :--- | :--- |
| Phase A Current (`SOA` -> `VSENA`) | `ADCA0` | `ADCA0 — J3 30` (`SOA -> VSENA`) | **UNVERIFIED - confirm on bench** |
| Phase B Current (`SOB` -> `VSENB`) | `ADCB0` | `ADCB0 — J3 28` (`SOB -> VSENB`) | **UNVERIFIED - confirm on bench** |

## 4. Hall Sensors & Quadrature Encoder (Feedback)

| Signal | Diagram (`wiring_feedback.png`) | Handwritten Sheet (`pin_map_handwritten.jpg`) | Status |
| :--- | :--- | :--- | :--- |
| Hall A | `GPIO40` | Not listed | **UNVERIFIED - confirm on bench** |
| Hall B | `GPIO41` | Not listed | **UNVERIFIED - confirm on bench** |
| Hall C | `GPIO42` | `GPIO 42 -> GPIO 56` | **UNVERIFIED - confirm on bench** |
| Encoder A (`eQEP1A`) | `GPIO20` | `GPIO 20 -> GPIO 27` | **UNVERIFIED - confirm on bench** |
| Encoder B (`eQEP1B`) | `GPIO21` | `GPIO 21 -> GPIO 25` | **UNVERIFIED - confirm on bench** |
| Encoder Index (`eQEP1I`) | `GPIO23` | `GPIO 23 -> GPIO 26` | **UNVERIFIED - confirm on bench** |

## 5. Power & Grounding

- **Logic supply:** LaunchPad `J1-1` (3.3 V) -> DRV8305EVM `VDD`
- **Encoder supply:** LaunchPad `J3-2` (5 V) -> Motor encoder Pin 4 (`5 V in`)
- **Motor power:** 24 V DC supply (`+24 V` / `GND`) -> DRV8305EVM `PVDD` / `GND`
- **Star ground:** LaunchPad `GND`, DRV8305EVM `GND`, encoder `GND`, and 24 V supply `GND` must share a common ground point.

## Handwritten Bench Sheet

![Handwritten pin map](wiring/pin_map_handwritten.jpg)
