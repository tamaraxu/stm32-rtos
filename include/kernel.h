#ifndef KERNEL_H
#define KERNEL_H
#include <stdint.h>

typedef struct {
    uint32_t *sp;   // stack pointer
} tcb_t;

void task_exit(void);
void task_create(tcb_t *t, uint32_t *stack, uint32_t words, void (*fn)(void));

#endif