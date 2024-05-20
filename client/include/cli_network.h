#ifndef __CLI_NETWORK_H
#define __CLI_NETWORK_H

#include <sys/socket.h> // 套接字 API
#include <netinet/in.h> // Internet 地址族
#include <arpa/inet.h>  // 定义 inet_addr

int initClientTcp(const char *server_ip, const char *server_port);
void closeClientTcp(int socket_fd);

#endif /* __CLI_NETWORK_H */