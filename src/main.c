#include <stdint.h>
#include "stm32f446.h"
#include "clock.h"
#include "uart.h"
#include "systick.h"

int main(void) {

    // initialize clocks
    clock_init();
    uart_init();
    systick_init();

    // turns on clock for GPIOA
    RCC_AHB1ENR |= 1u;
    // makes PA5 an output
    GPIOA_MODER = (((GPIOA_MODER) & ~(0x3u << 10)) | (0x1u << 10));

    // runs forever
    for (;;) {
        // toggles LED2
        GPIOA_ODR ^= (0x1u << 5);
        uart_putc('t');
        // delay
        // for (volatile uint32_t i = 0; i < 500000; i++) {}
        delay_ms(500);
    }
}