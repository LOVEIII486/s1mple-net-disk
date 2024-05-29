#ifndef __LOOP_QUEUE_H
#define __LOOP_QUEUE_H

typedef struct loop_queue_s
{
    int front;
    int rear;
    int capacity; // 最大为30
    int size;
    int **array;
} LoopQueue_t;

LoopQueue_t *createLoopQueue(int capacity);
void destroyLoopQueue(LoopQueue_t *queue);
int *enqueueLoop(LoopQueue_t *queue, int *element);
int *dequeueLoop(LoopQueue_t *queue);
int *front(LoopQueue_t *queue);
int *rear(LoopQueue_t *queue);
int isEmpty(LoopQueue_t *queue);
int isFull(LoopQueue_t *queue);

#endif /* __LOOP_QUEUE_H */