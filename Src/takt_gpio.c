
#include "takt_gpio.h"
#include <stdint.h>

/* STM32C031C6 hardware register definitions */
#define RCC_IOPENR   (*(volatile uint32_t *)0x40021034UL)
#define GPIOA_MODER  (*(volatile uint32_t *)0x50000000UL)
#define GPIOA_OTYPER (*(volatile uint32_t *)0x50000004UL)
#define GPIOA_BSRR   (*(volatile uint32_t *)0x50000018UL)

#define LED_PIN 5U

void takt_gpio_led_init(void)
{
    /* Enable GPIOA peripheral clock */
    RCC_IOPENR |= (1UL << 0);
    (void)RCC_IOPENR;

    /* Configure PA5 in output mode (01) */
    GPIOA_MODER &= ~(3UL << (LED_PIN * 2U));
    GPIOA_MODER |=  (1UL << (LED_PIN * 2U));

    /* Select push-pull output */
    GPIOA_OTYPER &= ~(1UL << LED_PIN);

    /* Start with the LED switched OFF */
    GPIOA_BSRR = (1UL << (LED_PIN + 16U));
}

void takt_gpio_led_set(bool on)
{
    if (on)
    {
        GPIOA_BSRR = (1UL << LED_PIN);
    }
    else
    {
        GPIOA_BSRR = (1UL << (LED_PIN + 16U));
    }
}
