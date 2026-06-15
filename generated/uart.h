#include <stdint.h>

#ifndef __UART_H__
#define __UART_H__

#define UART_BASE 0x60000000

#define UART_CR     (*(volatile uint32_t *)(UART_BASE + 0x00))
#define UART_MR     (*(volatile uint32_t *)(UART_BASE + 0x04))
#define UART_IER    (*(volatile uint32_t *)(UART_BASE + 0x08))
#define UART_IDR    (*(volatile uint32_t *)(UART_BASE + 0x0C))
#define UART_IMR    (*(volatile uint32_t *)(UART_BASE + 0x10))
#define UART_SR     (*(volatile uint32_t *)(UART_BASE + 0x14))
#define UART_RXDAT  (*(volatile uint32_t *)(UART_BASE + 0x18))
#define UART_TXDAT  (*(volatile uint32_t *)(UART_BASE + 0x1C))
#define UART_TXFL   (*(volatile uint32_t *)(UART_BASE + 0x20))
#define UART_RXFL   (*(volatile uint32_t *)(UART_BASE + 0x24))
#define UART_USR    (*(volatile uint32_t *)(UART_BASE + 0x28))

void uart_init(void);
void uart_enable_tx_interrupt(void);
void uart_disable_tx_interrupt(void);
void uart_enable_rx_interrupt(void);
void uart_disable_rx_interrupt(void);
void uart_putc(char c);
char uart_getc(void);
void uart_puts(char *str);
void uart_isr(void);

#endif