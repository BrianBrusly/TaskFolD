#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include "task.h"

pthread_mutex_t task_mutex;
sem_t task_semaphore;

void init_task_system() {
    pthread_mutex_init(&task_mutex, NULL);
    sem_init(&task_semaphore, 0, 1); // Binary semaphore for task execution
}

void cleanup_task_system() {
    pthread_mutex_destroy(&task_mutex);
    sem_destroy(&task_semaphore);
}

void* execute_task(void* arg) {
    int task_index = *(int*)arg;
    free(arg);

    pthread_mutex_lock(&task_mutex);
    if (tasks[task_index].is_completed) {
        pthread_mutex_unlock(&task_mutex);
        return NULL;
    }

    printf("Executing Task: %s (Priority: %d)\n", tasks[task_index].name, tasks[task_index].priority);
    tasks[task_index].is_completed = 1;
    pthread_mutex_unlock(&task_mutex);

    sem_post(&task_semaphore); // Signal task completion
    return NULL;
}

void execute_tasks() {
    pthread_t threads[MAX_TASKS];

    for (int i = 0; i < task_count; i++) {
        sem_wait(&task_semaphore); // Wait for a task slot
        int* task_index = malloc(sizeof(int));
        *task_index = i;
        pthread_create(&threads[i], NULL, execute_task, task_index);
    }

    for (int i = 0; i < task_count; i++) {
        pthread_join(threads[i], NULL);
    }
}
