#include <stdlib.h>

#include "../include/scheduler.h"

Scheduler *scheduler_create() {
    Scheduler *s = malloc(sizeof(Scheduler));
    if (s == NULL) {
        return NULL;     
    }
    return s;
}

void scheduler_destroy(Scheduler *s) {
    s->destroy(s);
    free(s);
}
