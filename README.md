# MultiMode BLDC Drive

Real-time multi-mode BLDC motor controller on TI C2000 F28379D with a DRV8305
gate driver: open-loop, closed-loop speed, torque, efficiency and regenerative
braking under an RTOS, with telemetry for data analysis.

## Objectives

- Build a staged, scope-verified motor control firmware stack on TMS320F28379D.
- Verify complementary ePWM generation with hardware dead-time before enabling the gate driver.
- Progress safely from open-loop three-phase SPWM to Hall/eQEP feedback, closed-loop speed, torque, efficiency/regen, and RTOS scheduling.

## Hardware

- TI LAUNCHXL-F28379D (TMS320F28379D, 200 MHz)
- TI BOOSTXL-DRV8305EVM gate driver
- Teknic M-2310P-LN-04K BLDC motor, 24 V, 7.1 A continuous, 6000 rpm
- 24 V DC supply with current limit (5 A or more)

## License

MIT. TI-derived files keep their original license headers.
