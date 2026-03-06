#include <stdio.h>

#include "../include/fcfs.h"
#include "../include/pcb.h"
#include "../include/scheduler.h"

#define MAX_TIME 20

int main(void) {
    PCB processes[] = {
        {1, 0, 5, 5, 1, 0, 0, 0, READY},
        {2, 1, 3, 3, 2, 0, 0, 0, READY},
        {3, 3, 8, 8, 1, 0, 0, 0, READY},
        {4, 4, 2, 2, 3, 0, 0, 0, READY},
    };
    u32 process_count = 4;

    Scheduler *s = scheduler_create();
    fcfs_init(s);

    u32 t = 0;
    PCB *current = NULL;
    while (t < MAX_TIME) {
        for (u32 i = 0; i < process_count; i++) {
            if (processes[i].arrival_time == t && processes[i].state == READY) {
                s->enqueue(s, &processes[i]);
            }
        }

        if (current == NULL || current->remaining_time == 0) {
            current = s->next(s);
        }

        if (current != NULL) {
            current->remaining_time--;
            printf("t=%d  PID %d  RUNNING (remaining: %d)\n", t, current->pid, current->remaining_time);
            if (current->remaining_time == 0) {
                current->state = TERMINATED;
                current->finish_time = t + 1;
                current->wait_time = (current->finish_time - current->arrival_time) - current->burst_time;
                printf("t=%d  PID %d  TERMINATED\n", t, current->pid);
            }
        } else {
            printf("t=%d  IDLE\n", t);
        }

        t++;
    }

    printf("\n--- Summary ---\n");
    printf("%-6s %-10s %-10s %-12s %-10s\n", "PID", "Arrival",
    "Burst", "Turnaround", "Wait");
    for (u32 i = 0; i < process_count; i++) {
        printf("%-6d %-10d %-10d %-12d %-10d\n",
            processes[i].pid,
            processes[i].arrival_time,
            processes[i].burst_time,
            processes[i].finish_time - processes[i].arrival_time,
            processes[i].wait_time);
    }

    float avg_turnaround = 0;
    float avg_wait = 0;
    for (u32 i = 0; i < process_count; i++) {
        avg_turnaround += processes[i].finish_time -
        processes[i].arrival_time;
        avg_wait += processes[i].wait_time;
    }
    avg_turnaround /= process_count;
    avg_wait /= process_count;

    printf("\nAvg Turnaround: %.2f\n", avg_turnaround);
    printf("Avg Wait:       %.2f\n", avg_wait);

    scheduler_destroy(s);

    return 0;
}
