#include "cli_utils.h"
#include "cli_network.h"
#include "cli_transfile.h"
#include "cli_command.h"
#include "cli_handler.h"

#define TEST

int main(int argc, char *argv[])
{

#ifndef TEST
    if (argc != 3)
    {
        PRINT_INFO("Usage: %s <server_ip> <server_port>", argv[0]);
        return 1;
    }
    const char *server_ip = argv[1];
    const char *server_port = argv[2];
#else
    const char *server_ip = "127.0.0.1";
    const char *server_port = "8080";
#endif

    int socket_fd = initClientTcp(server_ip, server_port);

    handleCommand(&socket_fd);

    int epoll_fd = epoll_create(1);
    epollAdd(epoll_fd, socket_fd);
    epollAdd(epoll_fd, STDIN_FILENO);
    while (1)
    {
        struct epoll_event events[10];
        int num = epoll_wait(epoll_fd, events, 10, -1);
        for (int i = 0; i < num; i++)
        {
            // 就绪fd
            int cfd = events[i].data.fd;
            if (cfd == STDIN_FILENO)
            {
                // 标准输入就绪
                char buf[60] = {0};
                handleCommand(&socket_fd);
            }
            else if (cfd == socket_fd)
            {
                // 对端数据到达, socket读就绪
                char buf[60] = {0};
                // 读数据
                int res_recv = recv(socket_fd, buf, sizeof(buf), 0);
                if (res_recv == 0)
                {
                    printf("对方断开 \n");
                }
                write(STDOUT_FILENO, buf, sizeof(buf));
            }
        }
    }

    closeClientTcp(socket_fd);

    return 0;
}