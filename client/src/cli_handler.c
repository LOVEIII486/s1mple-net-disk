#include "cli_handler.h"

#include <sys/epoll.h>
#include <sys/socket.h>

int epollAdd(int epoll_fd, int add_fd)
{
    struct epoll_event event;
    event.data.fd = add_fd;
    event.events = EPOLLIN;
    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, add_fd, &event);

    return 0;
}

int epollDel(int epoll_fd, int del_fd)
{
    epoll_ctl(epoll_fd, EPOLL_CTL_DEL, del_fd, NULL);

    return 0;
}

void handleCommand(int socket_fd)
{
    while (1)
    {
        char input[512];
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // 移除换行符

        Command_t command = parseCommand(input);

        if (isValidCommand(command.type))
        {
            send(socket_fd, &command, sizeof(Command_t), 0); // 先发送命令结构体
            switch (command.type)
            {
            case CMD_LS:
                printf("Executing ls command.\n");
                break;
            case CMD_CD:
                printf("Executing cd command with argument: %s \n", command.arg1);
                break;
            case CMD_PWD:
                printf("Executing pwd command.\n");
                break;
            case CMD_REMOVE:
                printf("Executing remove command with argument: %s\n", command.arg1);
                break;
            case CMD_MV:
                printf("Executing mv command with argument: %s\n", command.arg1);
                break;
            case CMD_MKDIR:
                printf("Executing mkdir command with argument: %s\n", command.arg1);
                break;
            case CMD_DOWNLOAD:
                printf("Executing download command with argument: %s\n", command.arg1);
                downloadFile(socket_fd, command.arg2);
                break;
            case CMD_UPLOAD:
                printf("Executing upload command with argument: %s %s\n", command.arg1, command.arg2);
                uploadFile(socket_fd, command.arg1, command.arg2);
                break;
            default:
                break;
            }
        }
        else
        {
            printf("Invalid command.\n");
            continue;
        }
    }
}