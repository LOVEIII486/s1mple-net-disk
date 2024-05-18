#include "thread_pool.h"
#include "utils.h"

Thread_Pool_t *createThreadPool(int thread_count)
{
    Thread_Pool_t *pool = (Thread_Pool_t *)calloc(1, sizeof(Thread_Pool_t));
    if (pool == NULL)
    {
        return NULL;
    }
    pool->thread_ids = (pthread_t *)calloc(thread_count, sizeof(pthread_t));
    if (pool->thread_ids == NULL)
    {
        free(pool);
        return NULL;
    }

    // 初始化任务队列
    createTaskQueue(&pool->task_queue);
    // 初始化锁
    pthread_mutex_init(&pool->lock, NULL);
    // 初始化条件变量
    pthread_cond_init(&pool->cond, NULL);

    // 创建线程
    for (int i = 0; i < thread_count; i++)
    {
        if (pthread_create(&pool->thread_ids[i], NULL, threadWorker, (void *)pool) != 0)
        {
            free(pool->thread_ids);
            free(pool);
            return NULL;
        }
        pool->active_threads++;
    }
    // 记录子线程个数
    pool->threads_num = thread_count;

    return pool;
}

void destroyThreadPool(Thread_Pool_t *pool)
{
    pthread_mutex_lock(&(pool->lock));
    pool->shutdown = 1;
    pthread_mutex_unlock(&(pool->lock));

    // 等待所有工作线程退出
    for (int i = 0; i < pool->threads_num; ++i)
    {
        pthread_cond_broadcast(&(pool->cond));
    }
    // 等待所有工作线程退出
    for (int i = 0; i < pool->threads_num; ++i)
    {
        pthread_join(pool->thread_ids[i], NULL);
    }

    destroyTaskQueue(&(pool->task_queue));
    free(pool->thread_ids);
    pthread_mutex_destroy(&(pool->lock));
    pthread_cond_destroy(&(pool->cond));
    free(pool);
}

void submitTask(Thread_Pool_t *pool, void (*function)(void *), void *arg)
{
    Task_t *task = (Task_t *)malloc(sizeof(Task_t));
    task->function = function;
    task->arg = arg;
    task->next = NULL;

    pthread_mutex_lock(&(pool->lock));
    enqueue(&pool->task_queue, task);
    pthread_cond_signal(&(pool->cond));
    pthread_mutex_unlock(&(pool->lock));
}

void *threadWorker(void *arg)
{
    Thread_Pool_t *pool = (Thread_Pool_t *)arg;

    while (1)
    {
        pthread_mutex_lock(&pool->lock);

        // 等待直到任务队列非空或线程池关闭
        while (pool->task_queue.size == 0 && !pool->shutdown)
        {
            pthread_cond_wait(&pool->cond, &pool->lock);
        }
        // 如果线程池已经关闭，则子线程退出
        if (pool->shutdown)
        {
            printf("thread %ld exit\n", pthread_self());
            pthread_mutex_unlock(&pool->lock);
            pthread_exit(NULL);
        }

        Task_t *task = dequeue(&pool->task_queue);
        pthread_mutex_unlock(&pool->lock);
        (*(task->function))(task->arg);
        free(task);
    }
    return NULL;
}