#define DEBUG
#define MAX_LOG_FILES 10

#include "config.h"
#include "logger.h"
#include "thread_pool.h"
//#include "network.h"
#include "utils.h"

#define CONFIG_FILE_PATH "./config/server.conf"

// 示例任务函数
void task_function(void *arg)
{
    int *num = (int *)arg;
    PRINT_DEBUG("Task executed with argument: %d", *num);
    LOG_DEBUG("task function", "Task executed with argument: %d",*num);
    sleep(1);
}


int main(int argc, char *argv[])
{
    // 加载服务器配置文件
    ServerConfig_t config;
    loadServerConfig(CONFIG_FILE_PATH, &config);
    // 初始化日志系统
    initLog(config.log_path);
    // 创建线程池
    ThreadPool_t *pool = createThreadPool(config.thread_pool_size);

    

    // 提交示例任务
    for (int i = 0; i < 10; i++)
    {
        int *arg = (int *)malloc(sizeof(int)); // 这里没有free
        *arg = i;
        submitTask(pool, task_function, (void *)arg);
        LOG_DEBUG("Server", "submit task %s with arg %d", "task_function", *arg);
    }

    sleep(1);

    // 销毁线程池
    destroyThreadPool(pool);
    // 关闭日志对象
    closeLog();

    return 0;
}