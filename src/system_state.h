#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include <pthread.h>

// System variables
extern volatile int task_load;
extern volatile int system_mode;

// Task status
extern volatile int emergency_active;
extern volatile int sensor_active;
extern volatile int telemetry_active;
extern volatile int ui_active;

// Synchronization
extern pthread_mutex_t mode_mutex;
extern pthread_cond_t mode_cond;

#endif
