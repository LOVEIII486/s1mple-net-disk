#include "cli_handler.h"
#include "cli_network.h"
#include <sys/socket.h>

void handleCommand(UserInfo_t *user, int socket_fd)
{
    char cmd_line[512] = {0};
    strcpy(cmd_line, "/");
    int len = sizeof(cmd_line);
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

            if (command.type == CMD_DOWNLOAD)
            {
                downloadFile(socket_fd, command.arg2);
            }
            else if (command.type == CMD_UPLOAD)
            {
                uploadFile(socket_fd, command.arg1, command.arg2);
            }
            else
            {
                Response_t resp;
                memset(&resp, 0, sizeof(Response_t));
                sendAll(socket_fd, &command, sizeof(Command_t), 0); // 先发送命令结构体

                if (recvAll(socket_fd, &resp, sizeof(resp) - sizeof(char *), 0) == 0)
                {
                    PRINT_INFO("Server closed connection");
                    break;
                }
                // 接收可变大小的 resp 部分
                if (resp.resp_len > 0)
                {
                    resp.resp = (char *)malloc(resp.resp_len + 1);
                    if (resp.resp == NULL)
                    {
                        PRINT_ERROR("failed to malloc resp.resp");
                        PRINT_INFO("failed to malloc resp.resp");
                        continue;
                    }

                    if (recvAll(socket_fd, resp.resp, resp.resp_len, 0) == 0)
                    {
                        PRINT_ERROR("Server closed connection while receiving response");
                        free(resp.resp);
                        break;
                    }
                    resp.resp[resp.resp_len] = '\0'; // 确保字符串以 '\0' 结尾
                }
                else
                {
                    resp.resp = NULL;
                }

                if (!resp.if_success)
                {
                    PRINT_INFO("Command execution failed!");
                    if (resp.resp != NULL)
                    {
                        puts(resp.resp);
                        free(resp.resp);
                    }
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
                    if (resp.resp != NULL)
                    {
                        puts(resp.resp);
                    }
                    break;
                case CMD_LL:
                    if (resp.resp != NULL)
                    {
                        puts(resp.resp);
                    }
                    break;
                case CMD_CD:
                    strcpy(cmd_line, resp.pwd);
                    break;
                case CMD_PWD:
                    puts(resp.pwd);
                    break;
                case CMD_REMOVE:
                case CMD_MV:
                case CMD_MKDIR:
                    if (resp.resp != NULL)
                    {
                        puts(resp.resp);
                    }
                default:
                    break;
                }

                // 释放 resp 内存
                if (resp.resp != NULL)
                {
                    free(resp.resp);
                }
            }
        }
        else
        {
            printf("Invalid command.\n");
            continue;
        }
    }
}
