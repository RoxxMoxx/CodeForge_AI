#include "uart.h"

int main(void) {
    uart_init();
    uart_enable_tx_interrupt();
    uart_enable_rx_interrupt();
    uart_puts("Hello World!");
    while (1);
}