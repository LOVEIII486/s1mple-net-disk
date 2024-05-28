#ifndef __NETWORK_H
#define __NETWORK_H

#include "utils.h"
#include <sys/socket.h> // 套接字 API
#include <netinet/in.h> // Internet 地址族
#include <arpa/inet.h>  // 定义 inet_addr

typedef struct
{
    char pwd[MAX_PATH_LEN];
    char name[256];
    char password[256];
    bool if_login;
} UserInfo_t;

/**
 * @brief 客户端信息结构体
 * 包括地址、端口、套接字、活跃时间等
 */
typedef struct client_s
{
    struct sockaddr_in addr; /**< socket地址 */
    socklen_t addr_len;      /**< socket地址长度 */
    char ip[16];             /**< ip地址 */
    int port;                /**< 端口 */
    int socket_fd;           /**< 套接字文件描述符 */
    int tunnel_fd;           /**< 套接字文件描述符 */
    time_t last_active_time; /**< 最后活跃时间 */
    char cur_path[256];
    UserInfo_t user_info;
} Client_t;

typedef struct
{
    Client_t *clients;
    int count;
    int max_clients;
} ClientList_t;

/**
 * @brief 服务端信息结构体
 *
 */
typedef struct server_s
{
    struct sockaddr_in addr; /**< socket地址 */
    socklen_t addr_len;      /**< socket地址长度 */
    char ip[16];             /**< ip地址 */
    int port;                /**< 端口 */
    int socket_fd;           /**< 套接字文件描述符 */
    int max_connections;     /**< 最大连接数 */
    int if_reuse;            /**< 是否可重用端口 */
} Server_t, Tunnel_t;

/**
 * @brief 服务器列表结构体
 *  存储主服务器server及其他用于上传下载的服务器tunnel
 */
typedef struct
{
    Server_t server;
    int tunnel_count;
    Tunnel_t *tunnel;
} ServerCluster_t;

/**
 * @brief 初始化服务器信息结构体
 * 从配置文件结构体加载参数
 * @param server 服务器信息结构体
 * @param config 配置文件结构体
 * @return int
 *  @retval -1 加载失败
 *  @retval 0 成功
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
 * @brief 初始化客户端表
 *
 * @param max_clients
 * @return ClientList_t*
 */
ClientList_t *initClientList(int max_clients);

/**
 * @brief 释放客户端表结构体
 *
 * @param client_list
 */
void freeClientList(ClientList_t *client_list);

/**
 * @brief 接收TCP连接
 *
 * @param server 服务器信息结构体
 * @param client 客户端信息结构体
 * @return int 返回 -1 连接失败
 */
int acceptConnection(Server_t *server, Client_t *client);
int acceptTunnelConnection(Tunnel_t *tunnel, Client_t *client);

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

ssize_t sendAll(int sockfd, const void *buffer, size_t length, int flags);
ssize_t recvAll(int sockfd, void *buffer, size_t length, int flags);
ServerCluster_t *initServerCluster(const ServerConfig_t *config);
void freeServerCluster(ServerCluster_t *cluster);

#endif /* __NETWORK_H */