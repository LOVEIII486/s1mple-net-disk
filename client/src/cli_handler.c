#include "cli_handler.h"

#include <sys/socket.h>

void handleCommand(int socket_fd)
{
    char cmd_line[1024] = "~";
    int len = ARR_LEN(cmd_line);
    while (1)
    {
        char input[512];
        printf("%.*s", len, cmd_line);
        printf("$ ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // 移除换行符

        Command_t command = parseCommand(input);

        if (isValidCommand(command.type))
        {
            Response_t resp;
            send(socket_fd, &command, sizeof(Command_t), 0); // 先发送命令结构体
            recv(socket_fd, &resp, sizeof(resp), 0);
            if (!resp.if_success)
            {
                PRINT_INFO("Command excute failed!");
                puts(resp.msg);
                continue;
            }
            switch (command.type)
            {
            case CMD_LOGIN:
                printf("Executing login command.\n");
                break;
            case CMD_QUIT:
                printf("Executing quit command.\n"); // 直接返回
                return;
            case CMD_LS:
                puts(resp.msg);
                break;
            case CMD_CD:
                strcpy(cmd_line, resp.pwd);
                break;
            case CMD_PWD:
                puts(resp.pwd);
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