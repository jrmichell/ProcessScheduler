#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "queue.h"

typedef struct Scheduler {
    void (*enqueue)(struct Scheduler *s, PCB *process);
    PCB *(*next)(struct Scheduler *s);
    void (*destroy)(struct Scheduler *s);
    void *data;
} Scheduler;

Scheduler *scheduler_create();

void scheduler_destroy(Scheduler *s);

#endif
