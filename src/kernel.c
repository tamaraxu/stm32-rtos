#include "kernel.h"
#include "stm32f446.h"

tcb_t *current;     // the task that is running now
static tcb_t *tail;  // most recently added task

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

    if (tail == 0) {
        t->next = t;    // t is the only task, points to itself
    }
    else {
        t->next = tail->next;   // new task points to the first one
        tail->next = t;         // old previous task points to the new one
    }
    tail = t;
}

void kernel_start(tcb_t *first) {
    SCB_SHPR3 |= (0xFFu << 16);     // give PendSV the lowest priority
    current = first;
    __asm volatile ("svc #0" ::: "memory");   // triggers SVC_Handler
    for (;;) {}                               // never reached
}

__attribute__((naked)) void SVC_Handler(void) {
    __asm volatile (
        "ldr   r0, =current      \n"  // r0 = address of current
        "ldr   r0, [r0]          \n"  // r0 = current (points to the TCB)
        "ldr   r0, [r0]          \n"  // r0 = current->sp (slot 240)
        "ldmia r0!, {r4-r11}     \n"  // load R4-R11, moving r0 up 8 slots
        "msr   psp, r0           \n"  // task stack pointer = slot 248
        "ldr   lr, =0xFFFFFFFD   \n"  // code for "return to a task, using PSP"
        "bx    lr                \n"  // CPU loads the other 8, including PC
    );
}

void yield(void) {
    SCB_ICSR = (1u << 28);                       // request PendSV
    __asm volatile ("dsb \n isb" ::: "memory");  // make sure it happens now
}

__attribute__((naked)) void PendSV_Handler(void) {
    __asm volatile (
        // save the running task
        "mrs   r0, psp           \n"  // r0 = its stack pointer
        "stmdb r0!, {r4-r11}     \n"  // push R4-R11 onto its stack
        "ldr   r1, =current      \n"  // r1 = address of current
        "ldr   r2, [r1]          \n"  // r2 = current
        "str   r0, [r2]          \n"  // current->sp = r0
        // pick the next task
        "ldr   r2, [r2, #4]      \n"  // r2 = current->next
        "str   r2, [r1]          \n"  // current = r2
        // load it (same idea as SVC_Handler)
        "ldr   r0, [r2]          \n"  // r0 = current->sp
        "ldmia r0!, {r4-r11}     \n"  // load R4-R11
        "msr   psp, r0           \n"  // switch to its stack
        "bx    lr                \n"  // CPU loads the rest, including PC
    );
}