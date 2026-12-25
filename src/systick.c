#include "systick.h"
#include "stm32f446.h"

static volatile uint32_t ticks = 0;

void systick_init(void) {
    SYST_RVR = 180000 - 1;
    SYST_CVR = 0x0u;
    SYST_CSR |= 0x7u;
}

void SysTick_Handler(void) {
    ticks++;
}

void delay_ms(uint32_t ms) {
    uint32_t start = ticks;
    while ((ticks - start) < ms) {}
}