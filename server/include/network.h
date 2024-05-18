#ifndef __NETWORK_H
#define __NETWORK_H

#include <sys/socket.h> // 套接字 API
#include <netinet/in.h> // Internet 地址族
#include <arpa/inet.h>  // 定义 inet_addr
#include "utils.h"

typedef struct client_s
{
    struct sockaddr_in addr;
    socklen_t addr_len;
    time_t last_active_time;
    int socket_fd;
} Client_t;

int initTcpSocket(int *server_socket_fd, const char *ip, const char *port, int max_connections);
int acceptConnection(int server_socket_fd, Client_t *client);
void updateActiveTime(Client_t *client);
void closeConnection(Client_t *client);


#endif /* __NETWORK_H */