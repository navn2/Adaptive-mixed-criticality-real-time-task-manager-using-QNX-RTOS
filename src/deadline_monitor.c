#include <stdio.h>
#include <time.h>

#include "deadline_monitor.h"

static struct timespec start_time;

void start_task_timer(const char *task_name)
{
    clock_gettime(CLOCK_MONOTONIC, &start_time);
}

void end_task_timer(const char *task_name, int deadline_ms)
{
    struct timespec end_time;
    clock_gettime(CLOCK_MONOTONIC, &end_time);

    long elapsed_ms =
        (end_time.tv_sec - start_time.tv_sec) * 1000 +
        (end_time.tv_nsec - start_time.tv_nsec) / 1000000;

    if(elapsed_ms > deadline_ms)
    {
        printf("DEADLINE MISS: %s (%ld ms)\n", task_name, elapsed_ms);
    }
}
