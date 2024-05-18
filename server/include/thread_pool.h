#ifndef __THREAD_POOL_H
#define __THREAD_POOL_H

#include "task_queue.h"
#include <pthread.h>

// 定义线程池
typedef struct pool_s
{
    pthread_t *thread_ids;   // 所有子线程id
    int threads_num;          // 子线程的数量
    int active_threads;      // 活跃线程数
    Task_Queue_t task_queue; // 任务队列
    pthread_mutex_t lock;    // 互斥锁，用于对线程池的操作进行加锁
    pthread_cond_t cond;     // 条件变量，用于进程间通信
    int shutdown;            // 线程池关闭标志
} Thread_Pool_t;

// 根据指定数量创建线程池
Thread_Pool_t *createThreadPool(int thread_count);

void destroyThreadPool(Thread_Pool_t *pool);

void submitTask(Thread_Pool_t *pool, void (*function)(void *), void *arg);

void *threadWorker(void *args);

#endif /* __THREAD_POOL_H */