#pragma once

#include "types.h"

typedef enum {
    READY = 0,
    RUNNING,
    TERMINATED
} ProcessState;

typedef struct {
    u32          pid;
    u32          arrival_time;
    u32          burst_time;
    u32          remaining_time;
    u32          priority;
    u32          start_time;
    u32          finish_time;
    u32          wait_time;
    ProcessState state;
} PCB;
