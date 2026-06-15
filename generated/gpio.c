#include "gpio.h"
#include <stdint.h>

// Define the registers of the GPIO controller
#define GPIO_DIRECTION_REGISTER ((volatile uint32_t *) (GPIO_BASE + 0x00))
#define GPIO_VALUE_REGISTER ((volatile uint32_t *) (GPIO_BASE + 0x04))
#define GPIO_PULL_REGISTER ((volatile uint32_t *) (GPIO_BASE + 0x08))
#define GPIO_DEBOUNCE_REGISTER ((volatile uint32_t *) (GPIO_BASE + 0x0C))
#define GPIO_INTERRUPT_ENABLE_REGISTER ((volatile uint32_t *) (GPIO_BASE + 0x10))
#define GPIO_INTERRUPT_STATUS_REGISTER ((volatile uint32_t *) (GPIO_BASE + 0x14))

// Initialize the GPIO controller
void gpio_init(void) {
    // Initialize all GPIO pins as inputs
    for (uint32_t i = 0; i < GPIO_PIN_COUNT; i++) {
        gpio_set_direction(i, GPIO_DIRECTION_INPUT);
    }
}

// Set the direction of a GPIO pin
void gpio_set_direction(uint32_t pin, gpio_direction_t direction) {
    // Check if the pin number is valid
    if (pin >= GPIO_PIN_COUNT) {
        return;
    }

    // Set the direction of the GPIO pin
    if (direction == GPIO_DIRECTION_INPUT) {
        *GPIO_DIRECTION_REGISTER &= ~(1 << pin);
    } else {
        *GPIO_DIRECTION_REGISTER |= (1 << pin);
    }
}

// Set the value of a GPIO pin
void gpio_set_value(uint32_t pin, uint32_t value) {
    // Check if the pin number is valid
    if (pin >= GPIO_PIN_COUNT) {
        return;
    }

    // Set the value of the GPIO pin
    if (value == 0) {
        *GPIO_VALUE_REGISTER &= ~(1 << pin);
    } else {
        *GPIO_VALUE_REGISTER |= (1 << pin);
    }
}

// Get the value of a GPIO pin
uint32_t gpio_get_value(uint32_t pin) {
    // Check if the pin number is valid
    if (pin >= GPIO_PIN_COUNT) {
        return 0;
    }

    // Get the value of the GPIO pin
    return (*GPIO_VALUE_REGISTER & (1 << pin)) ? 1 : 0;
}

// Set the pull resistor configuration of a GPIO pin
void gpio_set_pull(uint32_t pin, gpio_pull_t pull) {
    // Check if the pin number is valid
    if (pin >= GPIO_PIN_COUNT) {
        return;
    }

    // Set the pull resistor configuration of the GPIO pin
    if (pull == GPIO_PULL_UP) {
        *GPIO_PULL_REGISTER |= (1 << pin);
    } else if (pull == GPIO_PULL_DOWN) {
        *GPIO_PULL_REGISTER &= ~(1 << pin);
    } else {
        *GPIO_PULL_REGISTER &= ~(1 << pin);
    }
}

// Set the debounce configuration of a GPIO pin
void gpio_set_debounce(uint32_t pin, gpio_debounce_t debounce) {
    // Check if the pin number is valid
    if (pin >= GPIO_PIN_COUNT) {
        return;
    }

    // Set the debounce configuration of the GPIO pin
    if (debounce == GPIO_DEBOUNCE_ENABLE) {
        *GPIO_DEBOUNCE_REGISTER |= (1 << pin);
    } else {
        *GPIO_DEBOUNCE_REGISTER &= ~(1 << pin);
    }
}

// Enable interrupts for a GPIO pin
void gpio_enable_interrupt(uint32_t pin) {
    // Check if the pin number is valid
    if (pin >= GPIO_PIN_COUNT) {
        return;
    }

    // Enable interrupts for the GPIO pin
    *GPIO_INTERRUPT_ENABLE_REGISTER |= (1 << pin);
}

// Disable interrupts for a GPIO pin
void gpio_disable_interrupt(uint32_t pin) {
    // Check if the pin number is valid
    if (pin >= GPIO_PIN_COUNT) {
        return;
    }

    // Disable interrupts for the GPIO pin
    *GPIO_INTERRUPT_ENABLE_REGISTER &= ~(1 << pin);
}