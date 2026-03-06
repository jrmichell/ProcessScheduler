#ifndef QUEUE_H
#define QUEUE_H

#include "pcb.h"
#include "types.h"

typedef struct Node {
    PCB *process;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    usize size;
} Queue;

Queue *queue_create();
void queue_enqueue(Queue *q, PCB *process);
PCB *queue_dequeue(Queue *q);
PCB *queue_peek(Queue *q);
b8 queue_is_empty(Queue *q);
void queue_destroy(Queue *q);

#endif
