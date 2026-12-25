#include <stdint.h>
#include "stm32f446.h"
#include "clock.h"
#include "uart.h"
#include "systick.h"
#include "kernel.h"

#define STACK_SIZE 256

uint32_t stack1[STACK_SIZE]  __attribute__((aligned(8)));
uint32_t stack2[STACK_SIZE]  __attribute__((aligned(8)));
uint32_t stack3[STACK_SIZE]  __attribute__((aligned(8)));

tcb_t task1;
tcb_t task2;
tcb_t task3;

void task_a(void) { for (;;) { uart_putc('a'); delay_ms(500); } }
void task_b(void) { for (;;) { uart_putc('b'); delay_ms(500); } }
void task_led(void) { for (;;) { GPIOA_ODR ^= (1u << 5); delay_ms(250); } }

int main(void) {

    // initialize clocks
    clock_init();
    uart_init();

    // turns on clock for GPIOA
    RCC_AHB1ENR |= 1u;
    // makes PA5 an output
    GPIOA_MODER = (((GPIOA_MODER) & ~(0x3u << 10)) | (0x1u << 10));

    task_create(&task1, stack1, STACK_SIZE, task_a);
    task_create(&task2, stack2, STACK_SIZE, task_b);
    task_create(&task3, stack3, STACK_SIZE, task_led);

    systick_init();

    kernel_start(&task1);

    // // runs forever
    // for (;;) {
    //     // toggles LED2
    //     GPIOA_ODR ^= (0x1u << 5);
    //     // uart_putc('t');
    //     // for (volatile uint32_t i = 0; i < 500000; i++) {}
    //     delay_ms(500);
    // }
}