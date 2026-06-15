#include <stdint.h>

#ifndef GPIO_H
#define GPIO_H

// Define the base address of the GPIO controller
#define GPIO_BASE 0x44000000

// Define the number of GPIO pins
#define GPIO_PIN_COUNT 32

// Define the structure for a GPIO pin
typedef struct {
    uint32_t pin_number;
    uint32_t direction;
    uint32_t value;
    uint32_t pull;
    uint32_t debounce;
} gpio_pin_t;

// Define the possible directions for a GPIO pin
typedef enum {
    GPIO_DIRECTION_INPUT,
    GPIO_DIRECTION_OUTPUT
} gpio_direction_t;

// Define the possible pull resistor configurations
typedef enum {
    GPIO_PULL_NONE,
    GPIO_PULL_UP,
    GPIO_PULL_DOWN
} gpio_pull_t;

// Define the possible debounce configurations
typedef enum {
    GPIO_DEBOUNCE_NONE,
    GPIO_DEBOUNCE_ENABLE
} gpio_debounce_t;

// Function to initialize the GPIO controller
void gpio_init(void);

// Function to set the direction of a GPIO pin
void gpio_set_direction(uint32_t pin, gpio_direction_t direction);

// Function to set the value of a GPIO pin
void gpio_set_value(uint32_t pin, uint32_t value);

// Function to get the value of a GPIO pin
uint32_t gpio_get_value(uint32_t pin);

// Function to set the pull resistor configuration of a GPIO pin
void gpio_set_pull(uint32_t pin, gpio_pull_t pull);

// Function to set the debounce configuration of a GPIO pin
void gpio_set_debounce(uint32_t pin, gpio_debounce_t debounce);

// Function to enable interrupts for a GPIO pin
void gpio_enable_interrupt(uint32_t pin);

// Function to disable interrupts for a GPIO pin
void gpio_disable_interrupt(uint32_t pin);

#endif  // GPIO_H