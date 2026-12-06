
#ifndef TAKT_GPIO_H
#define TAKT_GPIO_H

#include <stdbool.h>

/* Initialise the onboard status LED on PA5. */
void takt_gpio_led_init(void);

/* Set the status LED to ON or OFF. */
void takt_gpio_led_set(bool on);

#endif /* TAKT_GPIO_H */
