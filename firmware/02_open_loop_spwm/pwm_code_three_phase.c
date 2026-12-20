//#############################################################################
//
// FILE:   pwm_code_three_phase.c
//
// PURPOSE:
//   Three-phase open-loop sinusoidal PWM (SPWM) generator for BLDC/PMSM drive.
//   Configures ePWM1, ePWM2, and ePWM3 as complementary pairs with 2 us
//   hardware dead-band and updates duty cycles 120 degrees apart at 5 kHz.
//
// TARGET:
//   TI LAUNCHXL-F28379D (TMS320F28379D, 200 MHz SYSCLK, 50 MHz measured TBCLK)
//   + BOOSTXL-DRV8305EVM (gate driver kept disabled via EN_GATE = 0)
//
// VERIFICATION:
//   Scope-verified on Yokogawa (2026-07-08): 4.9999 kHz carrier (200.0 us),
//   3.29 V logic amplitude, duty swing 9.7% to 87.2% at MOD_INDEX = 0.80.
//   Motor was NOT spun (EN_GATE held low).
//
// KNOWN ISSUES (see docs/pin-map.md and branch fix/known-issues):
//   - KNOWN: EN_GATE is set to GPIO19 here, conflicting with GPIO50 (diagram)
//            and GPIO22 (handwritten sheet) — UNVERIFIED on bench.
//   - KNOWN: MOD_INDEX = 0.80f is too high for safe motor start; do not enable
//            EN_GATE at this modulation index.
//   - KNOWN: AQ up/down actions produce inverted duty direction relative to
//            standard centre-aligned convention.
//
//#############################################################################

#include "driverlib.h"
#include "device.h"
#include "pins.h"
#include <math.h>

// -------------------------------------------------
// GPIO (defined in pins.h)
// -------------------------------------------------
#define LED1        PIN_LED1
#define EN_GATE     PIN_DRV_EN_GATE

// -------------------------------------------------
// PWM settings
// Effective TBCLK measured in your setup = 50 MHz
// Up-down mode:
// fPWM = TBCLK / (2 * PWM_PERIOD)
// 50 MHz / (2 * 5000) = 5 kHz
// -------------------------------------------------
#define PWM_PERIOD  5000U      // 5000 counts -> 200.0 us period (5.000 kHz) at 50 MHz TBCLK
#define DEAD_BAND   100U       // 2 us dead-time at 50 MHz TBCLK (100 * 20 ns = 2.0 us)

#define PWM_FREQ      5000.0f    // carrier frequency [Hz]
#define SINE_FREQ     3.333f     // target fundamental electrical frequency [Hz]
#define MOD_INDEX_MIN 0.10f      // safe low-modulation start [unitless]
#define MOD_INDEX_MAX 0.40f      // capped open-loop modulation index [unitless]
#define RAMP_RATE_HZ  1.0f       // V/f frequency ramp rate [Hz/s]

#define TWO_PI        6.283185307f // 2 * pi [rad]
#define PHASE_120     2.094395102f // 2 * pi / 3 [rad] (120 electrical degrees)

volatile float theta = 0.0f;
volatile float currentFreq = 0.5f;         // initial electrical frequency [Hz]
volatile float currentModIndex = MOD_INDEX_MIN;
volatile float angleStep = 0.0f;

void initEPWM(uint32_t base)
{
    EPWM_setTimeBaseCounterMode(base, EPWM_COUNTER_MODE_UP_DOWN);

    EPWM_setClockPrescaler(base,
                           EPWM_CLOCK_DIVIDER_1,
                           EPWM_HSCLOCK_DIVIDER_1);

    EPWM_setTimeBasePeriod(base, PWM_PERIOD);
    EPWM_setTimeBaseCounter(base, 0);

    EPWM_setCounterCompareValue(base,
                                EPWM_COUNTER_COMPARE_A,
                                PWM_PERIOD / 2);

    // ePWMxA output: HIGH below CMPA (pulse centered at TBCTR = 0) so duty = CMPA / PWM_PERIOD
    EPWM_setActionQualifierAction(base,
                                  EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_LOW,
                                  EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);

    EPWM_setActionQualifierAction(base,
                                  EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_HIGH,
                                  EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);

    // ePWMxB complementary output using dead-band
    EPWM_setDeadBandDelayMode(base, EPWM_DB_RED, true);
    EPWM_setDeadBandDelayMode(base, EPWM_DB_FED, true);

    EPWM_setRisingEdgeDeadBandDelayInput(base,
                                         EPWM_DB_INPUT_EPWMA);

    EPWM_setFallingEdgeDeadBandDelayInput(base,
                                          EPWM_DB_INPUT_EPWMA);

    EPWM_setDeadBandDelayPolarity(base,
                                  EPWM_DB_RED,
                                  EPWM_DB_POLARITY_ACTIVE_HIGH);

    EPWM_setDeadBandDelayPolarity(base,
                                  EPWM_DB_FED,
                                  EPWM_DB_POLARITY_ACTIVE_LOW);

    EPWM_setRisingEdgeDelayCount(base, DEAD_BAND);
    EPWM_setFallingEdgeDelayCount(base, DEAD_BAND);

    // Load CMPA safely at counter zero
    EPWM_setCounterCompareShadowLoadMode(base,
                                         EPWM_COUNTER_COMPARE_A,
                                         EPWM_COMP_LOAD_ON_CNTR_ZERO);
}

__interrupt void epwm1ISR(void)
{
    float dutyA;
    float dutyB;
    float dutyC;

    // Linear V/f ramp per 200 us ISR tick (1 / PWM_FREQ)
    if(currentFreq < SINE_FREQ)
    {
        currentFreq += RAMP_RATE_HZ / PWM_FREQ;
        if(currentFreq > SINE_FREQ)
        {
            currentFreq = SINE_FREQ;
        }
    }

    currentModIndex = MOD_INDEX_MIN +
                      (MOD_INDEX_MAX - MOD_INDEX_MIN) * (currentFreq / SINE_FREQ);
    angleStep = (TWO_PI * currentFreq) / PWM_FREQ;

    theta += angleStep;

    if(theta >= TWO_PI)
    {
        theta -= TWO_PI;
    }

    // Three-phase SPWM duties
    dutyA = 0.5f + 0.5f * currentModIndex * sinf(theta);
    dutyB = 0.5f + 0.5f * currentModIndex * sinf(theta - PHASE_120);
    dutyC = 0.5f + 0.5f * currentModIndex * sinf(theta + PHASE_120);

    EPWM_setCounterCompareValue(EPWM1_BASE,
                                EPWM_COUNTER_COMPARE_A,
                                (uint16_t)(dutyA * PWM_PERIOD));

    EPWM_setCounterCompareValue(EPWM2_BASE,
                                EPWM_COUNTER_COMPARE_A,
                                (uint16_t)(dutyB * PWM_PERIOD));

    EPWM_setCounterCompareValue(EPWM3_BASE,
                                EPWM_COUNTER_COMPARE_A,
                                (uint16_t)(dutyC * PWM_PERIOD));

    EPWM_clearEventTriggerInterruptFlag(EPWM1_BASE);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP3);
}

void main(void)
{
    Device_init();
    Device_initGPIO();

    Interrupt_initModule();
    Interrupt_initVectorTable();

    angleStep = (TWO_PI * currentFreq) / PWM_FREQ;

    // Blue LED
    GPIO_setPadConfig(LED1, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(LED1, GPIO_DIR_MODE_OUT);
    GPIO_writePin(LED1, 0);

    // SAFETY: keep DRV8305 gate driver disabled until pin map and fault path are verified
    GPIO_setPadConfig(EN_GATE, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(EN_GATE, GPIO_DIR_MODE_OUT);
    GPIO_writePin(EN_GATE, 0);

    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    // Phase A -> DRV8305 INHA / INLA (see docs/pin-map.md)
    GPIO_setPinConfig(GPIO_0_EPWM1A);
    GPIO_setPinConfig(GPIO_1_EPWM1B);

    // Phase B -> DRV8305 INHB / INLB (see docs/pin-map.md)
    GPIO_setPinConfig(GPIO_2_EPWM2A);
    GPIO_setPinConfig(GPIO_3_EPWM2B);

    // Phase C -> DRV8305 INHC / INLC (see docs/pin-map.md)
    GPIO_setPinConfig(GPIO_4_EPWM3A);
    GPIO_setPinConfig(GPIO_5_EPWM3B);

    initEPWM(EPWM1_BASE);
    initEPWM(EPWM2_BASE);
    initEPWM(EPWM3_BASE);

    // ePWM1 interrupt updates all three duties
    EPWM_setInterruptSource(EPWM1_BASE, EPWM_INT_TBCTR_ZERO);
    EPWM_enableInterrupt(EPWM1_BASE);
    EPWM_setInterruptEventCount(EPWM1_BASE, 1);

    Interrupt_register(INT_EPWM1, &epwm1ISR);
    Interrupt_enable(INT_EPWM1);

    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    EINT;
    ERTM;

    while(1)
    {
        GPIO_togglePin(LED1);
        DEVICE_DELAY_US(500000);
    }
}
