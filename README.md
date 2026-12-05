
# Takt

Real-Time Embedded Control Platform

## Overview

## Target Hardware

- STM32C031C6
- ARM Cortex-M0+

## Status

Phase 1: Development environment configured.
Initial STM32 firmware build successful.

**Real-Time Embedded Control Platform**

Takt is an embedded software engineering project focused on
real-time firmware, sensor integration, motor control, and
fault-tolerant embedded systems.

## Planned Technology Stack

- C / C++
- STM32
- FreeRTOS
- STM32CubeIDE
- Wokwi
- Git and GitHub

## Milestone 2 — GPIO Heartbeat

Implemented an LED heartbeat using direct STM32 GPIO register
access and a software delay loop.

Verified:
- PA5 output configuration
- GPIO set/reset using BSRR
- Continuous LED toggling in Wokwi
- Effect of changing the software delay iteration count


## Phase 1E — SysTick-Based Non-Blocking Heartbeat

### Objective

Replace the blocking software delay with an interrupt-driven
timing mechanism using the ARM Cortex-M0+ SysTick timer.

### Implementation

- Configured the SysTick timer through memory-mapped registers.
- Implemented a SysTick interrupt service routine (ISR).
- Created a volatile 32-bit millisecond counter.
- Implemented non-blocking LED scheduling.
- Used GPIOA_BSRR to toggle the onboard LED (PA5).
- Added unsigned arithmetic to handle timer counter wraparound.

### Timing Configuration

- Assumed system clock: 12 MHz
- Target SysTick interrupt frequency: 1 kHz
- SysTick reload value: 11,999
- Target heartbeat toggle interval: 500 ms
- Target complete LED cycle: 1 second

The timing configuration assumes the STM32 is running at
12 MHz. Actual timing accuracy must be validated against
the configured processor clock.

### Verification

Tests to complete in Wokwi:

1. Confirm firmware builds without errors.
2. Confirm the onboard LD4 LED blinks continuously.
3. Change the toggle interval from 500 ms to 1000 ms.
4. Confirm the LED changes state less frequently.
5. Restore the original 500 ms interval.

### Engineering Concepts

- Interrupt Service Routines (ISRs)
- ARM Cortex-M0+ SysTick timer
- Memory-mapped registers
- Volatile variables
- Non-blocking scheduling
- Unsigned integer wraparound
- Hardware timer configuration

### Known Limitations

- The application currently uses a simple polling-based
  cooperative scheduling approach.
- SysTick timing depends on the actual processor clock.
- No real-time operating system has been integrated.
- Scheduling latency and interrupt jitter have not yet
  been benchmarked.

### Next Steps

- Separate GPIO functionality into a reusable driver.
- Create a dedicated system timer module.
- Implement a reusable heartbeat scheduler.
- Add automated tests for scheduling behaviour.

