#include "uart.h"

void uart_init(void) {
    UART_MR = 0x00000000; // Reset mode register
    UART_IER = 0x00000000; // Disable all interrupts
    UART_IDR = 0x00000000; // Reset interrupt disable register
    UART_IMR = 0x00000000; // Reset interrupt mask register
    UART_SR = 0x00000000; // Reset status register
    UART_TXFL = 0x00000000; // Reset transmit FIFO level
    UART_RXFL = 0x00000000; // Reset receive FIFO level
    UART_USR = 0x00000000; // Reset UART user register
    UART_CR = 0x00000001; // Enable UART
}

void uart_enable_tx_interrupt(void) {
    UART_IER |= (1 << 0); // Enable transmit interrupt
    UART_IMR |= (1 << 0); // Mask transmit interrupt
}

void uart_disable_tx_interrupt(void) {
    UART_IDR |= (1 << 0); // Disable transmit interrupt
    UART_IMR &= ~(1 << 0); // Unmask transmit interrupt
}

void uart_enable_rx_interrupt(void) {
    UART_IER |= (1 << 1); // Enable receive interrupt
    UART_IMR |= (1 << 1); // Mask receive interrupt
}

void uart_disable_rx_interrupt(void) {
    UART_IDR |= (1 << 1); // Disable receive interrupt
    UART_IMR &= ~(1 << 1); // Unmask receive interrupt
}

void uart_putc(char c) {
    while ((UART_SR & (1 << 0)) == 0); // Wait for transmit FIFO to be empty
    UART_TXDAT = (uint32_t)c;
}

char uart_getc(void) {
    while ((UART_SR & (1 << 1)) == 0); // Wait for receive FIFO to be full
    return (char)UART_RXDAT;
}

void uart_puts(char *str) {
    while (*str != '\0') {
        uart_putc(*str);
        str++;
    }
}

void uart_isr(void) {
    if (UART_SR & (1 << 0)) { // Transmit interrupt
        // Handle transmit interrupt
    }
    if (UART_SR & (1 << 1)) { // Receive interrupt
        // Handle receive interrupt
    }
}