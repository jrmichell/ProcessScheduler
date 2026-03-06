# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

A C-based OS process scheduler simulation for learning purposes. Implements common CPU scheduling algorithms with a focus on clarity over performance.

## Build & Run

```bash
make          # build the project
make clean    # remove build artifacts
make run      # build and run
make test     # build and run tests
```

The project uses GCC with `-Wall -Wextra -g` flags. The binary is output to `bin/scheduler`.

## Project Structure

```
src/          # scheduler algorithm implementations and main entry point
include/      # header files / public interfaces
tests/        # test programs for each scheduler
bin/          # compiled output (gitignored)
obj/          # object files (gitignored)
```

## Architecture

- **PCB (Process Control Block)** — core data structure representing a process; defined in `include/pcb.h`
- **Scheduler interface** — each algorithm implements a common interface (enqueue, schedule/tick, dequeue) defined in `include/scheduler.h`
- **Algorithms** live in separate files (e.g., `src/fcfs.c`, `src/rr.c`, `src/sjf.c`) and are selected at runtime or compile time
- **Simulation loop** in `src/main.c` drives the clock, feeds processes to the active scheduler, and collects metrics (turnaround time, wait time, CPU utilization)
