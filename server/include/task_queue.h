#ifndef __TASK_QUEUE_H
#define __TASK_QUEUE_H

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
} Task_Queue_t;

void createTaskQueue(Task_Queue_t *queue);
void destroyTaskQueue(Task_Queue_t *queue);
int enqueue(Task_Queue_t *queue, Task_t*task);
Task_t *dequeue(Task_Queue_t *queue);

#endif /* __TASK_QUEUE_H */
