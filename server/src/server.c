#include "utils.h"
#include "logger.h"
#include "thread_pool.h"
#include "network.h"
#include "transfile.h"
#include "handler.h"
#include "epoll.h"

#define CONFIG_FILE_PATH "./config/server.conf"

int main(int argc, char *argv[])
{
    ServerConfig_t config; // 加载服务器配置文件
    loadServerConfig(CONFIG_FILE_PATH, &config);
    initLog(config.log_path);   // 初始化日志系统
    chdir(config.storage_path); // 修改工作目录到服务器存储文件的目录

    // 创建线程池
    ThreadPool_t *pool = createThreadPool(config.thread_pool_size);
    Server_t server; // 初始化服务器参数结构体
    initServer(&server, &config);
    initTcpSocket(&server); // 初始化TCP连接

    // 初始化客户端列表结构体
    ClientList_t *client_list = initClientList(config.max_connections);

    int epoll_fd = epoll_create(1);
    epollAdd(epoll_fd, server.socket_fd);
    while (1)
    {
        struct epoll_event events[5];
        int event_num = epoll_wait(epoll_fd, events, 5, -1);
        for (int i = 0; i < event_num; i++)
        {
            int cfd = events[i].data.fd; // 就绪fd
            if (cfd == server.socket_fd) // 接收新连接
            {
                for (int n = 0; n < config.max_connections; n++)
                {
                    // 找到一个空的客户端结构体接收连接
                    if (client_list->clients[n].socket_fd == -1)
                    {
                        acceptConnection(&server, &client_list->clients[n]);
                        epollAdd(epoll_fd, client_list->clients[n].socket_fd);
                        break;
                    }
                }
            }
            else // 说明有客户端的socket就绪
            {
                for (int n = 0; n < config.max_connections; n++)
                {
                    // 找到对应的客户端信息结构体
                    if (cfd == client_list->clients[n].socket_fd)
                    {
                        if (handleCommand(pool, &client_list->clients[n]) != 0)
                        {
                            epollDel(epoll_fd, cfd);
                            closeConnection(&client_list->clients[n]);
                        }
                        break;
                    }
                }
            }
        }
    }

    destroyThreadPool(pool); // 销毁线程池
    closeLog();              // 关闭日志对象

    return 0;
}
