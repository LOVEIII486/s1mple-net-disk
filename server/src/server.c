#include "thread_pool.h"
#include "utils.h"
#include "unistd.h"

// 示例任务函数
void example_task_function(void *arg)
{
    int *num = (int *)arg;
    printf("Task executed with argument: %d\n", *num);
    // sleep(1);
}

int main(int argc, char *argv[])
{
    Thread_Pool_t *pool = createThreadPool(4); // 创建一个包含4个线程的线程池

    // 添加一些示例任务
    for (int i = 0; i < 10; i++)
    {
        int *arg = (int *)malloc(sizeof(int));
        *arg = i;
        submitTask(pool, example_task_function, (void *)arg);
        // usleep(5);
    }

    // 等待所有任务执行完毕
    sleep(1);
    printf("finished\n");

    destroyThreadPool(pool); // 销毁线程池

    return 0;
}