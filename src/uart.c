#include <stdint.h>
#include "stm32f446.h"

void uart_init(void) {
    // enable clock for GPIOA
    RCC_AHB1ENR |= 1u;
    // enable clock for USART2
    RCC_APB1ENR |= (1u << 17);

    GPIOA_MODER &= ~(0xFu << 4);
    GPIOA_MODER |= (0xAu << 4);

    GPIOA_AFRL &= ~(0xFFu << 8);
    GPIOA_AFRL |= (0x77u << 8);

    USART2_BRR = 0x187;

    USART2_CR1 |= (1u << 13);
    USART2_CR1 |= (1u << 3);
}

void uart_putc(char c) {    // take character itself
    while (!(USART2_SR & (1u << 7))) {}

    USART2_DR = (uint8_t)c;
}