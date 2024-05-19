#ifndef __NETWORK_H
#define __NETWORK_H

#include "utils.h"
#include <sys/socket.h> // 套接字 API
#include <netinet/in.h> // Internet 地址族
#include <arpa/inet.h>  // 定义 inet_addr

/**
 * @brief 客户端信息结构体
 * 包括地址、端口、套接字、活跃时间等
 */
typedef struct client_s
{
    struct sockaddr_in addr; /**< socket地址 */
    socklen_t addr_len;      /**< socket地址长度 */
    char ip[16];             /**< ip地址 */
    char port[5];            /**< 端口 */
    int socket_fd;           /**< 套接字文件描述符 */
    time_t last_active_time; /**< 最后活跃时间 */
} Client_t;

/**
 * @brief 服务端信息结构体
 *
 */
typedef struct server_s
{
    struct sockaddr_in addr; /**< socket地址 */
    socklen_t addr_len;      /**< socket地址长度 */
    char ip[16];             /**< ip地址 */
    char port[5];            /**< 端口 */
    int socket_fd;           /**< 套接字文件描述符 */
    int max_connections;     /**< 最大连接数 */
    int if_reuse;            /**< 是否可重用端口 */
} Server_t;

/**
 * @brief 初始化服务器信息结构体
 * 从配置文件结构体加载参数
 * @param server 服务器信息结构体
 * @param config 配置文件结构体
 * @return int 返回 -1 加载失败
 */
int initServer(Server_t *server, const ServerConfig_t *config);
/**
 * @brief 初始化TCP连接
 * 
 * @param server 服务器信息结构体
 * @return int 返回 -1 初始化失败
 */
int initTcpSocket(Server_t *server);
/**
 * @brief 接收TCP连接
 * 
 * @param server 服务器信息结构体
 * @param client 客户端信息结构体
 * @return int 返回 -1 连接失败
 */
int acceptConnection(Server_t *server, Client_t *client);
/**
 * @brief 关闭客户端连接
 * 
 * @param client 客户端信息结构体
 */
void closeConnection(Client_t *client);
/**
 * @brief 更新客户端最后一次活跃时间
 * 
 * @param client 客户端信息结构体
 */
void updateActiveTime(Client_t *client);

#endif /* __NETWORK_H */