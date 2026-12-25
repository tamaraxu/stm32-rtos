#include "kernel.h"

void task_exit(void) {
    while (1) {}
}

// t = pointer to task control block
// stack = pointer to stack array
// words = stack size in words (256)
// fn = pointer to the function the task will run
void task_create(tcb_t *t, uint32_t *stack, uint32_t words, void (*fn)(void)) {
    // start just outside the stack array at stack[256]
    // this is safe bc nothing is written there, allows first value to land at stack[255]
    uint32_t *sp = stack + words;

    // use *(--sp) so stack always points to last thing it pushed
    *(--sp) = 0x01000000u;          // xPSR: thumb bit
    *(--sp) = (uint32_t)fn & ~1u;   // PC: where the task starts
    *(--sp) = (uint32_t)task_exit;  // LR: where task goes if fn returns

    for (int i = 0; i < 13; i++) {
        *(--sp) = 0;                // set R0-R12 to 0
    }

    t->sp = sp;                     // saves stack position to tcb
}