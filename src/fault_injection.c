#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#include "system_state.h"
#include "fault_injection.h"

volatile int inject_fault = 0;

void *fault_listener(void *arg)
{
    char ch;

    while(1)
    {
        ch = getchar();

        if(ch == 'f' || ch == 'F')
        {
            inject_fault = 1;
        }
    }
}

void *fault_generator(void *arg)
{
    while(1)
    {
        if(inject_fault)
        {
            pthread_mutex_lock(&mode_mutex);

            for(int i = 0; i < 20; i++)
            {
                task_load += 5;
                usleep(50000);
            }

            pthread_mutex_unlock(&mode_mutex);

            inject_fault = 0;
        }

        usleep(100000);
    }
}

void start_fault_injection()
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, fault_listener, NULL);
    pthread_create(&t2, NULL, fault_generator, NULL);
}
