#include "handler.h"
#include "logger.h"

#include <sys/socket.h>


void task_function(void *arg)
{
    int *num = (int *)arg;
    PRINT_DEBUG("Task executed with argument: %d", *num);
    LOG_DEBUG("task function", "Task executed with argument: %d", *num);
    sleep(1);
}

void handleCommand(void *arg)
{
    int client_socket_fd = *(int *)arg;
    int bytes_received;

    Command_t command;
    while (1)
    {
        memset(&command, 0, sizeof(command));
        // 接收客户端发送的命令
        bytes_received = recv(client_socket_fd, &command, sizeof(command), MSG_NOSIGNAL); // 避免客户端断开导致服务端结束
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
            PRINT_INFO("Received command from client: %d", command.type);
            LOG_INFO("handleCommand", "Received command from client: %d",command.type);

            // 在这里根据接收到的命令执行相应的操作，这里只是简单的回显
            if (send(client_socket_fd, &command, sizeof(command), MSG_NOSIGNAL) < 0)
            {
                PRINT_ERROR("send command");
                LOG_ERROR("handleCommand", "Failed to send command");
            }
        }
    }

    close(client_socket_fd);
}