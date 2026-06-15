#include "gpio.h"
#include <stdint.h>

int main() {
    // Initialize the GPIO controller
    gpio_init();

    // Set the direction of GPIO pin 0 as output
    gpio_set_direction(0, GPIO_DIRECTION_OUTPUT);

    // Set the value of GPIO pin 0 to high
    gpio_set_value(0, 1);

    // Get the value of GPIO pin 1
    uint32_t value = gpio_get_value(1);

    // Set the pull resistor configuration of GPIO pin 2 to pull-up
    gpio_set_pull(2, GPIO_PULL_UP);

    // Set the debounce configuration of GPIO pin 3 to enable
    gpio_set_debounce(3, GPIO_DEBOUNCE_ENABLE);

    // Enable interrupts for GPIO pin 4
    gpio_enable_interrupt(4);

    // Disable interrupts for GPIO pin 5
    gpio_disable_interrupt(5);

    return 0;
}