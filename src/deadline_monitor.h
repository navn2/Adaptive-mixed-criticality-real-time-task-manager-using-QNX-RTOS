#ifndef DEADLINE_MONITOR_H
#define DEADLINE_MONITOR_H

void start_task_timer(const char *task_name);
void end_task_timer(const char *task_name, int deadline_ms);

#endif
