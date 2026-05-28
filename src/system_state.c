#include "system_state.h"

// Load + mode
volatile int task_load = 0;
volatile int system_mode = 0;

// Task status
volatile int emergency_active = 1;
volatile int sensor_active = 1;
volatile int telemetry_active = 1;
volatile int ui_active = 1;

// Sync primitives
pthread_mutex_t mode_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t mode_cond = PTHREAD_COND_INITIALIZER;
