GPIO Driver
================

Introduction
------------

This is a production-quality GPIO driver that supports 32 GPIO pins, interrupt support, pull-up support, pull-down support, and debounce support. The driver is designed to be used on a microcontroller with a GPIO controller at base address 0x44000000.

Features
--------

* 32 GPIO pins
* Interrupt support
* Pull-up support
* Pull-down support
* Debounce support

Usage
-----

To use the GPIO driver, include the gpio.h header file in your source code and call the functions provided by the driver. The functions are:

* gpio_init: Initializes the GPIO controller
* gpio_set_direction: Sets the direction of a GPIO pin
* gpio_set_value: Sets the value of a GPIO pin
* gpio_get_value: Gets the value of a GPIO pin
* gpio_set_pull: Sets the pull resistor configuration of a GPIO pin
* gpio_set_debounce: Sets the debounce configuration of a GPIO pin
* gpio_enable_interrupt: Enables interrupts for a GPIO pin
* gpio_disable_interrupt: Disables interrupts for a GPIO pin

Example
--------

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

    return 0;
}