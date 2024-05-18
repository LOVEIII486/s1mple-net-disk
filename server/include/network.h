#ifndef __NETWORK_H
#define __NETWORK_H

#include "utils.h"
#include <sys/socket.h> // 套接字 API
#include <netinet/in.h> // Internet 地址族
#include <arpa/inet.h>  // 定义 inet_addr

typedef struct client_s
{
    struct sockaddr_in addr;
    socklen_t addr_len;
    char ip[16];
    char port[5];
    int socket_fd;
    time_t last_active_time;
} Client_t;

typedef struct server_s
{
    struct sockaddr_in addr;
    socklen_t addr_len;
    char ip[16];
    char port[5];
    int socket_fd;
    int max_connections;
    int if_reuse;
} Server_t;

int initServer(Server_t *server, const ServerConfig_t *config);

int initTcpSocket(Server_t *server);

int acceptConnection(Server_t *server, Client_t *client);
void closeConnection(Client_t *client);

void updateActiveTime(Client_t *client);

#endif /* __NETWORK_H */