# QNX Adaptive RTOS Task Scheduler & Monitor

An adaptive real-time scheduling, monitoring, and fault-mitigation framework designed for QNX Neutrino RTOS. The system demonstrates real-time thread management, dynamic CPU load tracking, deadline monitoring, and an automated task-degradation mechanism to preserve critical operations under high CPU load conditions.

---

## Architecture Overview

The system runs on the QNX Neutrino RTOS and uses the POSIX threads (`pthread`) library. It models a common RTOS scenario: maintaining high-priority system-critical tasks while dynamically suspending lower-priority, non-critical tasks during periods of system overload.

```
                  +--------------------------------+
                  |     Fault Injection Thread     |  <-- Keypress 'F'
                  +--------------------------------+
                                  |
                                  v (Increments Load)
+------------------------------------------------------------------+
|                           System State                           |
|       (volatile int task_load, volatile int system_mode)         |
+------------------------------------------------------------------+
          ^                       ^                      ^
          | (Generates Load)      | (Suspends/Resumes)   | (Decays & Clamps)
          |                       v                      v
+-------------------+   +--------------------+   +-------------------+
| Real-time Tasks   |   | Synchronization    |   |    CPU Monitor    |
| - Emergency (30)  |   | - pthread_mutex_t  |   | - system_monitor  |
| - Sensor (25)     |   | - pthread_cond_t   |   +-------------------+
| - Telemetry (15)  |   +--------------------+
| - UI (10)         |
+-------------------+
```

### 1. Threading and Priorities
Threads are created using the `SCHED_FIFO` (First-In, First-Out) real-time scheduling policy with explicit priority settings. The tasks are defined as follows:

*   **Emergency Task (Priority 30):** High-priority critical thread simulating urgent system responses. Runs in a loop with a nominal sleep period of 120ms.
*   **Sensor Task (Priority 25):** High-priority telemetry ingestion thread simulating high-frequency sensor reads. Runs in a loop with a nominal sleep period of 170ms.
*   **Telemetry Task (Priority 15):** Low-priority background communications thread. Runs in a loop with a nominal sleep period of 500ms.
*   **UI Task (Priority 10):** Lowest-priority user-interface thread. Runs in a loop with a nominal sleep period of 700ms.

### 2. Adaptive Mitigation (Normal vs. Critical Mode)
*   **Normal Mode (`system_mode = 0`):** All four threads run concurrently.
*   **Critical Mode (`system_mode = 1`):** Triggered when the measured `task_load` exceeds **80%**. The `system_monitor` transitions the state to Critical. The low-priority `telemetry_task` and `ui_task` react by safely suspending their own execution using a POSIX condition variable (`pthread_cond_wait`) and mutex (`pthread_mutex_t`). This relinquishes CPU cycles entirely to the `emergency_task` and `sensor_task`.
*   **Restoration:** Once `task_load` decays below the threshold, the system transitions back to Normal Mode, signaling the condition variable via `pthread_cond_broadcast` to wake up the suspended tasks.

### 3. Deadline Monitoring
Each task utilizes a monotonic clock (`CLOCK_MONOTONIC`) to measure its execution interval:
*   `start_task_timer()` captures the start time.
*   `end_task_timer()` computes the elapsed time in milliseconds. If the execution interval exceeds the preset deadline (150ms for Emergency, 200ms for Sensor, 600ms for Telemetry, 800ms for UI), a `DEADLINE MISS` warning is logged to the console.

### 4. Interactive Fault Injection
The system supports runtime fault injection through two internal threads:
*   `fault_listener`: Listens for standard input. When the key `f` or `F` is pressed, it raises the `inject_fault` flag.
*   `fault_generator`: Detects the `inject_fault` flag and simulates a rapid CPU spike by iteratively incrementing `task_load` by 100% over a 1-second interval.

---

## Directory Structure

```
adaptive_scheduler/
├── .project                   # Eclipse / Momentics Project descriptor
├── .cproject                  # Eclipse C/C++ Project configuration
├── .gitignore                 # Excludes build outputs and user settings
├── Makefile                   # QNX Platform-aware Makefile
├── src/                       # Source Directory
│   ├── main.c                 # Application entry point
│   ├── system_state.h/.c      # Global system variables and mutexes
│   ├── task_manager.h/.c      # Real-time task creation and threads
│   ├── cpu_monitor.h/.c       # Monitor thread and console dashboard
│   ├── deadline_monitor.h/.c  # Monotonic clock deadline tracker
│   └── fault_injection.h/.c   # Keypress-driven CPU load generator
└── build/                     # Compiled binaries (generated on build)
```

---

## Build Instructions

This project is built to compile with the QNX C/C++ compiler toolchain (`qcc`) via the standard command line or Momentics IDE.

### Command Line Build
Ensure your QNX Software Development Platform (SDP) environment variables are sourced (e.g., `qnxsdp-env.sh` or `qnxsdp-env.bat`).

To build the default `x86_64` debug variant:
```bash
make
```

To specify a platform (e.g., `armv7le` or `x86_64`) and build profile (`debug` or `release`):
```bash
make PLATFORM=x86_64 BUILD_PROFILE=release
```

To clean the build directory:
```bash
make clean
```

### Momentics IDE Import
1. Open **Momentics IDE**.
2. Select **File -> Import...**
3. Choose **General -> Existing Projects into Workspace** and click **Next**.
4. Browse to the `adaptive_scheduler` root directory.
5. Ensure the project is checked and click **Finish**.
6. Use the IDE build buttons to cross-compile for your target architecture.

---

## Running and Testing

1. Transfer the compiled binary from the host system to your QNX target (e.g., via `ftp`, `scp`, or a shared filesystem). The binary is located at:
   `build/<PLATFORM>-<BUILD_PROFILE>/adaptive_scheduler`
2. Run the application as `root` (or with sufficient privileges to set real-time thread priorities using `SCHED_FIFO`):
   ```bash
   ./adaptive_scheduler
   ```
3. Observe the live console dashboard.
4. **Inject a Fault:** Press the `F` key and press `Enter` in the console window. The dashboard will show:
   *   The CPU load spiking above 80%.
   *   The system mode switching from `NORMAL` to `CRITICAL`.
   *   The state of the `Telemetry Task` and `UI Task` changing from `ACTIVE` to `STOPPED`.
5. Observe the load decay back to normal levels over subsequent monitor cycles, triggering a transition back to `NORMAL` mode and resuming all tasks.
