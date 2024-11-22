#include <stdio.h>
#include <string.h>
#include "task.h"

Task tasks[MAX_TASKS]; // Array to hold tasks
int task_count = 0; // Number of tasks

void add_task(const char* name, int priority) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Maximum task limit reached.\n");
        return;
    }

    tasks[task_count].id = task_count + 1;
    strncpy(tasks[task_count].name, name, 99);
    tasks[task_count].priority = priority;
    tasks[task_count].is_completed = 0;
    task_count++;
}

void print_tasks() {
    for (int i = 0; i < task_count; i++) {
        
        printf("Task ID: %d, Name: %s, Priority: %d, Completed: %s\n", tasks[i].id, tasks[i].name, tasks[i].priority, tasks[i].is_completed ? "Yes" : "No");
    
    }

}
