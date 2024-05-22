#include "handler.h"
#include "logger.h"

#include <sys/socket.h>

void handleCommand(ThreadPool_t *pool, Client_t *client)
{

    while (1)
    {
        Command_t *cmd = CALLOC(Command_t, 1); // 接收客户端发送的命令
        int bytes_received;
        // 设置MSG_NOSIGNAL避免客户端断开导致服务端结束，设置MSG_WAITALL确保完整接收到了指令结构体
        bytes_received = recv(client->socket_fd, cmd, sizeof(Command_t), MSG_NOSIGNAL | MSG_WAITALL);
        // 设置命令结构体里用于记录对应客户端socket_fd，要放在recv后面
        cmd->client_fd = client->socket_fd;
        if (bytes_received < 0)
        {
            PRINT_ERROR("Error in recv");
            LOG_WARNING("handleCommand", "Error in recv");
        }
        else if (bytes_received == 0)
        {
            PRINT_INFO("Client disconnected");
            LOG_INFO("handleCommand", "Client disconnected");
            break;
        }
        else
        {
            PRINT_INFO("Received command from client: %s %s %s",
                       cmd->name, cmd->arg1, cmd->arg2);
            LOG_INFO("handleCommand", "Received command from client: %s %s %s",
                     cmd->name, cmd->arg1, cmd->arg2);

            switch (cmd->type)
            {
            case CMD_LS:
                printf("Executing ls command.\n");
                break;
            case CMD_CD:
                printf("Executing cd command with argument: %s \n", cmd->arg1);
                break;
            case CMD_PWD:
                printf("Executing pwd command.\n");
                break;
            case CMD_REMOVE:
                printf("Executing remove command with argument: %s\n", cmd->arg1);
                break;
            case CMD_MV:
                printf("Executing mv command with argument: %s\n", cmd->arg1);
                break;
            case CMD_MKDIR:
                printf("Executing mkdir command with argument: %s\n", cmd->arg1);
                break;
            case CMD_DOWNLOAD:
                PRINT_INFO("sendfile to client");
                submitTask(pool, sendFile, (void *)cmd);
                break;
            case CMD_UPLOAD:
                PRINT_INFO("recvfile from client");
                submitTask(pool, recvFile, (void *)cmd);
                sleep(5);
                break;
            default:
                PRINT_INFO("invalid command, how can client send that?!");
                break;
            }
        }
    }
    closeConnection(client);
}