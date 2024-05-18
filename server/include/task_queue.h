#ifndef __TASK_QUEUE_H
#define __TASK_QUEUE_H

#include <stdlib.h>
#include <ctype.h>

typedef struct task_s
{
    void (*function)(void *);
    void *arg;
    struct task_s *next;
} Task_t;

typedef struct task_queue_s
{
    Task_t *front;
    Task_t *rear;
    int size;
} TaskQueue_t;

TaskQueue_t *createTaskQueue();
void destroyTaskQueue(TaskQueue_t *queue);
int enqueue(TaskQueue_t *queue, Task_t *task);
Task_t *dequeue(TaskQueue_t *queue);

#endif /* __TASK_QUEUE_H */
