#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sched.h>

#include "task_manager.h"
#include "system_state.h"
#include "deadline_monitor.h"

void create_thread(pthread_t *thread, void *(*func)(void *), int priority)
{
    pthread_attr_t attr;
    struct sched_param param;

    pthread_attr_init(&attr);
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);

    param.sched_priority = priority;
    pthread_attr_setschedparam(&attr, &param);

    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);

    pthread_create(thread, &attr, func, NULL);
}

// HIGH PRIORITY TASKS
void *emergency_task(void *arg)
{
    while(1)
    {
        emergency_active = 1;

        start_task_timer("Emergency Task");

        task_load += 1;

        usleep(120000);

        end_task_timer("Emergency Task", 150);
    }
}

void *sensor_task(void *arg)
{
    while(1)
    {
        sensor_active = 1;

        start_task_timer("Sensor Task");

        task_load += 1;

        usleep(170000);

        end_task_timer("Sensor Task", 200);
    }
}

// LOW PRIORITY TASKS (WITH REAL SUSPENSION)

void *telemetry_task(void *arg)
{
    while(1)
    {
        pthread_mutex_lock(&mode_mutex);

        while(system_mode == 1)
        {
            telemetry_active = 0;
            pthread_cond_wait(&mode_cond, &mode_mutex);
        }

        pthread_mutex_unlock(&mode_mutex);

        telemetry_active = 1;

        start_task_timer("Telemetry Task");

        task_load += 1;

        usleep(500000);

        end_task_timer("Telemetry Task", 600);
    }
}

void *ui_task(void *arg)
{
    while(1)
    {
        pthread_mutex_lock(&mode_mutex);

        while(system_mode == 1)
        {
            ui_active = 0;
            pthread_cond_wait(&mode_cond, &mode_mutex);
        }

        pthread_mutex_unlock(&mode_mutex);

        ui_active = 1;

        start_task_timer("UI Task");

        task_load += 1;

        usleep(700000);

        end_task_timer("UI Task", 800);
    }
}

void init_tasks()
{
    pthread_t t1, t2, t3, t4;

    create_thread(&t1, emergency_task, 30);
    create_thread(&t2, sensor_task, 25);
    create_thread(&t3, telemetry_task, 15);
    create_thread(&t4, ui_task, 10);
}
