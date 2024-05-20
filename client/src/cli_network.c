#include "cli_network.h"
#include "cli_utils.h"

int initClientTcp(const char *server_ip, const char *server_port)
{
    struct sockaddr_in server_addr;
    int socket_fd;
    // 创建套接字
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0)
    {
        perror("socket creation failed");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(server_port));
    server_addr.sin_addr.s_addr = inet_addr(server_ip);

    // 连接到服务器
    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("connection failed");
        close(socket_fd);
        return -1;
    }

    return socket_fd;
}

void closeClientTcp(int socket_fd)
{
    if (socket_fd >= 0)
    {
        close(socket_fd);
        socket_fd = -1;
    }
}