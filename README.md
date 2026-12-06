
## Phase 1F — GPIO Driver Refactoring

### Objective

Improve firmware maintainability by separating hardware-specific
GPIO operations from the main application.

### Implementation

Created two new files:

- `Inc/takt_gpio.h`
- `Src/takt_gpio.c`

The GPIO driver provides two functions:

- `takt_gpio_led_init()` — initialises the onboard LED.
- `takt_gpio_led_set(bool on)` — controls the LED state.

### Architecture

The application is responsible for deciding when the LED changes
state.

The GPIO driver is responsible for configuring and controlling
the STM32 hardware.

This separation reduces hardware-specific dependencies in the
main application.

### Hardware Configuration

- Microcontroller: STM32C031C6
- Development board: NUCLEO-C031C6
- Status LED: LD4
- GPIO pin: PA5
- Output configuration: push-pull
- GPIO control: memory-mapped registers

### Verification

- Firmware successfully compiled in STM32CubeIDE.
- Refactored firmware executed in Wokwi.
- Onboard LED continued blinking.
- Heartbeat interval was changed to verify scheduling behaviour.
- Original 500 ms toggle interval was restored.

### Engineering Concepts

- Modular embedded software architecture
- Header and source file separation
- Encapsulation of hardware access
- Reusable driver interfaces
- Separation of application logic from peripheral control
- Regression testing

### Known Limitations

- The GPIO driver currently supports only the onboard LED.
- Register addresses are specific to the STM32C031 family.
- Hardware behaviour has been validated in simulation,
  not on a physical development board.
- Automated unit tests have not yet been added.

### Next Steps

- Extract SysTick configuration into a system timer module.
- Separate heartbeat scheduling from main.c.
- Introduce host-based unit testing.


75b2a9ece3091b22590c26b29e3573c99c02ba2372b207453bf500dd56eb552f