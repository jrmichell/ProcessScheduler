#ifndef FCFS_H
#define FCFS_H

#include <stdlib.h>

#include "../include/queue.h"
#include "../include/scheduler.h"

typedef struct {
    Queue* ready_queue;
} FcfsData;

void fcfs_enqueue(Scheduler *s, PCB *process);

PCB *fcfs_next(Scheduler *s);

void fcfs_destroy(Scheduler *s);

void fcfs_init(Scheduler *s);

#endif
