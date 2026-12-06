
#ifndef TAKT_TIMER_H
#define TAKT_TIMER_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Initialise SysTick to generate one interrupt
 * every millisecond.
 *
 * core_clock_hz must match the actual CPU clock.
 * Returns false if the configuration is unsupported.
 *
 * Call once during startup.
 */
bool takt_timer_init(uint32_t core_clock_hz);

/* Return elapsed milliseconds modulo 2^32. */
uint32_t takt_timer_millis(void);

#endif /* TAKT_TIMER_H */
