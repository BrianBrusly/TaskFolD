#include <stdio.h>
#include "task.h"
#include "scheduler.h"

int main() {
    init_task_system(); // Initialize the task system

    // Add some example tasks
    add_task("Task 1", 1);
    add_task("Task 2", 2);
    add_task("Task 3", 1);

    printf("Executing tasks...");
    execute_tasks(); // Execute tasks with synchronization

    cleanup_task_system(); // Clean up resources

    return 0;
}
