#ifndef __THREAD_POOL_H
#define __THREAD_POOL_H

#include "task_queue.h"
#include <pthread.h>

/**
 * @brief 线程池结构体
 * 
 */
typedef struct pool_s
{
    pthread_t *thread_ids;   // 所有子线程id
    int threads_num;         // 子线程的数量
    int active_threads;      // 活跃线程数
    TaskQueue_t *task_queue; // 任务队列
    pthread_mutex_t lock;    // 互斥锁，用于对线程池的操作进行加锁
    pthread_cond_t cond;     // 条件变量，用于进程间通信
    int shutdown;            // 线程池关闭标志
} ThreadPool_t;

/**
 * @brief 根据指定数量创建线程池
 *
 * @param thread_count
 * @return ThreadPool_t*
 */
ThreadPool_t *createThreadPool(int thread_count);

/**
 * @brief 销毁线程池
 *
 * @param pool
 */
void destroyThreadPool(ThreadPool_t *pool);

/**
 * @brief
 *
 * @param pool
 * @param function
 * @param arg
 */
void submitTask(ThreadPool_t *pool, void (*function)(void *), void *arg);

/**
 * @brief
 *
 * @param args
 * @return void*
 */
void *threadWorker(void *args);

#endif /* __THREAD_POOL_H */