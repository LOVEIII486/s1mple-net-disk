#include "utils.h"
#include "config.h"
#include "logger.h"
#include "thread_pool.h"
#include "network.h"
#include "handle.h"

#define CONFIG_FILE_PATH "./config/server.conf"

int main(int argc, char *argv[])
{

    ServerConfig_t config; // 加载服务器配置文件
    loadServerConfig(CONFIG_FILE_PATH, &config);
    initLog(config.log_path); // 初始化日志系统

    // 创建线程池
    ThreadPool_t *pool = createThreadPool(config.thread_pool_size);
    Server_t server; // 初始化服务器参数结构体
    initServer(&server, &config);
    initTcpSocket(&server); // 初始化TCP连接

    Client_t client[5];
    memset(client, 0, sizeof(client));

    while (1)
    {
        for (int i = 0; i < 5; i++)
        {
            if (!client[i].socket_fd)
            {
                acceptConnection(&server, &client[i]);
                submitTask(pool, handle_command, (void *)&client[i].socket_fd);
                LOG_DEBUG("Sever", "submit task from %s", client[i].ip);
            }
        }
    }

    destroyThreadPool(pool); // 销毁线程池

    closeLog(); // 关闭日志对象
    return 0;
}

