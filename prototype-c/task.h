#ifndef TASK_H
#define TASK_H

#define MAX_TASKS 10

typedef struct {
    int id;
    char name[100];
    int priority; // Priority of the task
    int is_completed; // 0: not completed, 1: completed
} Task;

extern Task tasks[MAX_TASKS];
extern int task_count;

// Task-related functions
void add_task(const char* name, int priority);
void print_tasks();

#endif
