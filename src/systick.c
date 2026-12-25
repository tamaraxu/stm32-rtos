#include "systick.h"
#include "stm32f446.h"

static volatile uint32_t ticks = 0;

void systick_init(void) {
    SYST_RVR = 180000 - 1;  // reset reload value register
    SYST_CVR = 0x0u;        // clear current value (since value is unknown after reset)
    SYST_CSR |= 0x7u;       // current value register, counts down from RVR
}

void SysTick_Handler(void) {
    ticks++;
    SCB_ICSR = (1u << 28);   // request PendSV
}

void delay_ms(uint32_t ms) {
    // waits until gap between start  and current tick > delay
    uint32_t start = ticks;
    while ((ticks - start) < ms) {}
}