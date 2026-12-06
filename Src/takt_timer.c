
#include "takt_timer.h"

/* ARM Cortex-M0+ SysTick registers */
#define SYST_CSR (*(volatile uint32_t *)0xE000E010UL)
#define SYST_RVR (*(volatile uint32_t *)0xE000E014UL)
#define SYST_CVR (*(volatile uint32_t *)0xE000E018UL)

#define TAKT_TICKS_PER_SECOND 1000UL
#define SYSTICK_MAX_RELOAD 0x00FFFFFFUL

/* Private millisecond counter, updated by the ISR. */
static volatile uint32_t g_milliseconds = 0U;

void SysTick_Handler(void)
{
    g_milliseconds++;
}

bool takt_timer_init(uint32_t core_clock_hz)
{
    /* A 1 ms tick requires an exact integer divisor. */
    if ((core_clock_hz == 0U) ||
        (core_clock_hz % TAKT_TICKS_PER_SECOND != 0U))
    {
        return false;
    }

    uint32_t cycles_per_tick =
        core_clock_hz / TAKT_TICKS_PER_SECOND;

    /* SysTick has a 24-bit reload register. */
    if ((cycles_per_tick < 2U) ||
        ((cycles_per_tick - 1U) > SYSTICK_MAX_RELOAD))
    {
        return false;
    }

    /* Stop SysTick during configuration. */
    SYST_CSR = 0U;

    /* Reset the application timebase. */
    g_milliseconds = 0U;

    /* Configure a 1 ms interrupt period. */
    SYST_RVR = cycles_per_tick - 1U;

    /* Clear current count and COUNTFLAG. */
    SYST_CVR = 0U;

    /* Processor clock + interrupt + timer enable. */
    SYST_CSR = (1UL << 2) |
               (1UL << 1) |
               (1UL << 0);

    return true;
}

uint32_t takt_timer_millis(void)
{
    return g_milliseconds;
}
