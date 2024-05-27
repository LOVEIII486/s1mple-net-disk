#ifndef __CLI_NETWORK_H
#define __CLI_NETWORK_H

#include <sys/socket.h> // 套接字 API
#include <netinet/in.h> // Internet 地址族
#include <arpa/inet.h>  // 定义 inet_addr

typedef struct
{
    struct sockaddr_in addr; /**< socket地址 */
    socklen_t addr_len;      /**< socket地址长度 */
    char ip[16];             /**< ip地址 */
    int port;                /**< 端口 */
    int socket_fd;           /**< 套接字文件描述符 */
    int max_connections;     /**< 最大连接数 */
    int if_reuse;            /**< 是否可重用端口 */
} Tunnel_t;

int initClientTcp(const char *server_ip, int server_port);
void closeClientTcp(int socket_fd);

ssize_t sendAll(int sockfd, const void *buffer, size_t length, int flags);
ssize_t recvAll(int sockfd, void *buffer, size_t length, int flags);

int connectTunnel(int socket_fd, Tunnel_t *tunnel);

#endif /* __CLI_NETWORK_H */