#ifndef KERNEL_H
#define KERNEL_H
#include <stdint.h>

typedef struct tcb {
    uint32_t *sp;       // stack pointer
    struct tcb *next;   // task to run after current one
} tcb_t;

void task_exit(void);
void task_create(tcb_t *t, uint32_t *stack, uint32_t words, void (*fn)(void));
void kernel_start(tcb_t *first);
void yield(void);

#endif