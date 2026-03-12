#include "../include/fcfs.h"

void fcfs_enqueue(Scheduler* s, PCB* process) {
    FcfsData* data = (FcfsData*)s->data;
    queue_enqueue(data->ready_queue, process);
}

PCB* fcfs_next(Scheduler* s) {
    FcfsData* data = (FcfsData*)s->data;
    return queue_dequeue(data->ready_queue);
}

void fcfs_destroy(Scheduler* s) {
    FcfsData* data = (FcfsData*)s->data;
    queue_destroy(data->ready_queue);
    free(data);
}

void fcfs_init(Scheduler* s) {
    FcfsData* data = malloc(sizeof(FcfsData));
    if (data == NULL) {
        return;
    }
    data->ready_queue = queue_create();

    s->enqueue = fcfs_enqueue;
    s->next    = fcfs_next;
    s->destroy = fcfs_destroy;
    s->data    = data;
}
