#include "handler.h"
#include "logger.h"
#include <sys/socket.h>

// 示例任务函数
void task_function(void *arg)
{
    int *num = (int *)arg;
    PRINT_DEBUG("Task executed with argument: %d", *num);
    LOG_DEBUG("task function", "Task executed with argument: %d", *num);
    sleep(1);
}

void handleCommand(void *arg)
{
    int *socket = (int *)arg;
    int client_socket = *socket;
    int bytes_received;

    Command_t command;
    while (1)
    {
        memset(&command, 0, sizeof(command));
        // 接收客户端发送的命令
        bytes_received = recv(client_socket, &command, sizeof(command), 0);
        if (bytes_received < 0)
        {
            PRINT_ERROR("Error in recv");
            exit(EXIT_FAILURE);
        }
        else if (bytes_received == 0)
        {
            printf("Client disconnected\n");
            break;
        }
        else
        {
            printf("Received command from client: %d\n", command.type);

            // 在这里根据接收到的命令执行相应的操作，这里只是简单的回显
            if (send(client_socket, &command, sizeof(command), 0) < 0)
            {
                perror("Error in send");
                exit(EXIT_FAILURE);
            }
        }
    }

    close(client_socket);
}