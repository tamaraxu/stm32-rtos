// guard to ensure heaader is only included once per c file
#ifndef UART_H
#define UART_H

void uart_init(void);
void uart_putc(char c);

#endif