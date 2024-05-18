#include "task_queue.h"
#include "utils.h"

void createTaskQueue(Task_Queue_t *queue)
{
    queue = (Task_Queue_t *)calloc(1, sizeof(Task_Queue_t));
}

void destroyTaskQueue(Task_Queue_t *queue)
{
    Task_t *curr = queue->front;
    while (curr != NULL)
    {
        Task_t *tmp = curr->next;
        free(curr);
        curr = tmp;
    }
    free(queue);
}

// TODO:阻塞队列
int enqueue(Task_Queue_t *queue, Task_t *task)
{
    // 判断队列为空或非空
    if (queue->size == 0)
    {
        queue->front = task;
        queue->rear = task;
    }
    else
    {
        queue->rear->next = task;
        queue->rear = task;
    }

    queue->size++;

    return true;
}

Task_t *dequeue(Task_Queue_t *queue)
{
    if (queue->front == NULL)
    {
        return NULL;
    }

    Task_t *task = queue->front;
    queue->front = task->next;

    if (queue->size == 1)
    {
        queue->rear = NULL;
    }
    queue->size--;

    return task;
}