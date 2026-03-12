#include <stdlib.h>

#include "../include/queue.h"

Queue* queue_create() {
    Queue* q = malloc(sizeof(Queue));
    if (q == NULL) {
        return NULL;
    }

    q->head = NULL;
    q->tail = NULL;
    q->size = 0;

    return q;
}

void queue_enqueue(Queue* q, PCB* process) {
    Node* new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        return;
    }

    new_node->process = process;
    new_node->next    = NULL;

    if (queue_is_empty(q)) {
        q->head = new_node;
    } else {
        q->tail->next = new_node;
    }

    q->tail = new_node;
    q->size++;
}

PCB* queue_dequeue(Queue* q) {
    if (queue_is_empty(q)) {
        return NULL;
    }

    Node* old_head = q->head;
    PCB*  process  = old_head->process;
    q->head        = q->head->next;

    if (queue_is_empty(q)) {
        q->tail = NULL;
    }

    free(old_head);
    q->size--;

    return process;
}

PCB* queue_peek(Queue* q) {
    if (queue_is_empty(q)) {
        return NULL;
    }
    return q->head->process;
}

b8 queue_is_empty(Queue* q) {
    if (q->head == NULL) {
        return 1;
    }
    return 0;
}

void queue_destroy(Queue* q) {
    Node* current = q->head;
    for (usize i = 0; i < q->size; i++) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    free(q);
}
