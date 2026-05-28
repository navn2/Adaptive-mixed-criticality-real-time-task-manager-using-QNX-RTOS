#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#include "cpu_monitor.h"
#include "system_state.h"

void print_task_status()
{
    printf("Emergency Task : %s\n", emergency_active ? "ACTIVE" : "STOPPED");
    printf("Sensor Task    : %s\n", sensor_active ? "ACTIVE" : "STOPPED");
    printf("Telemetry Task : %s\n", telemetry_active ? "ACTIVE" : "STOPPED");
    printf("UI Task        : %s\n", ui_active ? "ACTIVE" : "STOPPED");
}

void *system_monitor(void *arg)
{
    while(1)
    {
        sleep(2);

        // STEP 1: Decide mode
        pthread_mutex_lock(&mode_mutex);

        if(task_load > 80)
        {
            system_mode = 1;
        }
        else
        {
            system_mode = 0;
            pthread_cond_broadcast(&mode_cond);
        }

        pthread_mutex_unlock(&mode_mutex);

        // STEP 2: allow tasks to react
        usleep(100000);

        // STEP 3: print dashboard
        printf("\033[2J\033[H");

        printf("=====================================\n");
        printf("   ADAPTIVE REAL-TIME SYSTEM (QNX)\n");
        printf("=====================================\n\n");

        printf("CPU LOAD      : %d%%\n", task_load);
        printf("SYSTEM MODE   : %s\n\n",
               system_mode ? "CRITICAL" : "NORMAL");

        printf("------------- TASK STATUS ------------\n");

        print_task_status();

        printf("-------------------------------------\n\n");
        printf("Press 'F' to inject fault\n");

        // STEP 4: reset load safely
        pthread_mutex_lock(&mode_mutex);

        // Decay
        task_load = task_load * 0.4;

        // Clamp
        if(task_load > 100)
            task_load = 100;

        if(task_load < 5)
            task_load = 0;

        pthread_mutex_unlock(&mode_mutex);
    }
}

void start_cpu_monitor()
{
    pthread_t monitor;
    pthread_create(&monitor, NULL, system_monitor, NULL);
}
