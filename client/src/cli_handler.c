#include "cli_handler.h"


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
    struct epoll_event event;
    event.data.fd = del_fd;
    event.events = EPOLLIN;
    epoll_ctl(epoll_fd, EPOLL_CTL_DEL, del_fd, &event);

    return 0;
}

void handleCommand(void *arg)
{
    int socket_fd = *(int *)arg;
    while (1)
    {
        char input[256];
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // 移除换行符
        input[strcspn(input, "\n")] = '\0';

        Command_t command = parseCommand(input);

        if (isValidCommand(command.type))
        {
            send(socket_fd, &command, sizeof(command), 0);
            switch (command.type)
            {
            case CMD_LS:
                printf("Executing ls command.\n");
                break;
            case CMD_CD:
                printf("Executing cd command with argument: %s\n", command.arg1);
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
                break;
            case CMD_UPLOAD:
                printf("Executing upload command with argument: %s\n", command.arg1);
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

        Command_t command2;
        recv(socket_fd, &command2, sizeof(command2), 0);
        printf("command = %d\n", command2.type);
    }
}