#include <stdio.h>
#include <unistd.h>

#include "task_manager.h"
#include "cpu_monitor.h"
#include "fault_injection.h"

int main()
{
    printf("Adaptive RTOS System Starting...\n");

    init_tasks();
    start_cpu_monitor();
    start_fault_injection();

    while(1)
    {
        sleep(10);
    }

    return 0;
}
