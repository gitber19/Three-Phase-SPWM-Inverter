//#############################################################################
//
// FILE:   pins.h
//
// PURPOSE:
//   Centralized GPIO pin definitions for LAUNCHXL-F28379D <-> BOOSTXL-DRV8305EVM.
//   UNTESTED: confirm physical continuity against docs/pin-map.md before
//   enabling EN_GATE.
//
//#############################################################################

#ifndef PINS_H
#define PINS_H

// LaunchPad user LED
#define PIN_LED1            31U     // LaunchPad blue LED (GPIO31)

// Gate driver control (see docs/pin-map.md conflict note)
// UNVERIFIED - confirm on bench: code had GPIO19, diagram has GPIO50,
// handwritten sheet maps GPIO50 -> GPIO22.
#define PIN_DRV_EN_GATE     22U     // Proposed bench-sheet EN_GATE GPIO (UNTESTED)
#define PIN_DRV_NFAULT      53U     // UNVERIFIED - confirm on bench (diagram GPIO53, sheet GPIO32)

#endif // PINS_H
