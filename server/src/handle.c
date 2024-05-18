#include "handle.h"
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

void handle_command(void *arg)
{
    int *socket = (int *)arg;
    int client_socket = *socket;
    char buffer[1024];
    int bytes_received;

    while (1)
    {
        // 接收客户端发送的命令
        bytes_received = recv(client_socket, buffer, 1024, 0);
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
            buffer[bytes_received] = '\0';
            printf("Received command from client: %s\n", buffer);

            // 在这里根据接收到的命令执行相应的操作，这里只是简单的回显
            if (send(client_socket, buffer, strlen(buffer), 0) < 0)
            {
                perror("Error in send");
                exit(EXIT_FAILURE);
            }
        }
    }

    close(client_socket);
}
