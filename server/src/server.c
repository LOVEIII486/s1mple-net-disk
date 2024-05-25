#include "utils.h"
#include "logger.h"
#include "thread_pool.h"
#include "network.h"
#include "handler/handler.h"
#include "db/db.h"
//#include "get_hash.h"

#define CONFIG_FILE_PATH "./config/server_config.json"

int main(int argc, char *argv[])
{
    ServerConfig_t config; // 加载服务器配置文件
    loadServerConfig(CONFIG_FILE_PATH, &config);
    initLog(config.log_path); // 初始化日志系统

    // 创建线程池
    ThreadPool_t *pool = createThreadPool(config.thread_pool_size);
    Server_t server; // 初始化服务器参数结构体
    initServer(&server, &config);

    /* char sha256[EVP_MAX_MD_SIZE * 2 + 1] = {0};
    getHashMD5("file2", sha256);
    puts(sha256); */

    MYSQL *conn;
    conn = mysql_init(NULL);
    if (mysql_real_connect(conn, "127.0.0.1", "netdisk",
                           "netdiskwangdao", "simple_netdisk", 0, NULL, 0))
    {
        printf("connected!\n");
    }

    // 初始化客户端列表结构体
    ClientList_t *client_list = initClientList(config.max_connections);

    initTcpSocket(&server); // 初始化TCP连接

    // 服务端开始处理新的连接
    int epoll_fd = epoll_create(1);
    handleEpollEvent(epoll_fd, pool, &server, client_list);

    freeClientList(client_list); // 释放客户端列表结构体
    destroyThreadPool(pool);     // 销毁线程池
    closeLog();                  // 关闭日志对象

    PRINT_INFO("Server shutdown successfully. Bye!");

    return 0;
}
