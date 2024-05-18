#include "config.h"
#include "logger.h"
#include "thread_pool.h"

#include "utils.h"
#include "unistd.h"


#define CONFIG_FILE_PATH "./config/server.conf"

// 示例任务函数
void task_function(void *arg)
{
    int *num = (int *)arg;
    //printf("Task executed with argument: %d\n", *num);
    LOG_INFO("task function", "Task executed with argument: %d", *num);
    sleep(1);
}

int main(int argc, char *argv[])
{
    ServerConfig_t config;
    loadServerConfig(CONFIG_FILE_PATH, &config);
    initLog(config.log_path);

    ThreadPool_t *pool = createThreadPool(4); // 创建一个包含4个线程的线程池
    // 添加一些示例任务
    for (int i = 0; i < 10; i++)
    {
        int *arg = (int *)malloc(sizeof(int));
        *arg = i;
        submitTask(pool, task_function, (void *)arg);
        LOG_INFO("server", "submit task %s with arg %d","task_function",*arg);
    }
    // 等待所有任务执行完毕
    sleep(1);
    destroyThreadPool(pool); // 销毁线程池

    closeLog(); // 关闭日志对象

    return 0;
}