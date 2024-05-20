#include "handler.h"
#include "logger.h"
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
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

static int getFileInfo(int file_fd, const char *file_path, const char *dest_path, FileInfo_t *file_info)
{
    struct stat file_stat;
    if (fstat(file_fd, &file_stat) == -1)
    {
        PRINT_ERROR("fstat");
        return -1;
    }

    const char *file_name = strrchr(file_path, '/');
    if (file_name == NULL)
    {
        file_name = file_path;
    }
    else
    {
        file_name++;
    }

    strncpy(file_info->file_name, file_name, MAX_NAME_LEN - 1);
    file_info->file_name[MAX_NAME_LEN - 1] = '\0';

    strncpy(file_info->dest_path, dest_path, MAX_PATH_LEN - 1);
    file_info->dest_path[MAX_PATH_LEN - 1] = '\0';

    file_info->file_size = file_stat.st_size;

    return 0;
}

int recvFile(int client_fd, const char *dest_path)
{
    char buffer[BUFFER_SIZE];
    ssize_t bytes_received, bytes_written;
    int file_fd;
    FileInfo_t file_info;

    bytes_received = recv(client_fd, &file_info, sizeof(FileInfo_t), 0);
    if (bytes_received != sizeof(FileInfo_t))
    {
        PRINT_ERROR("recv file_info");
        return -1;
    }

    LOG_INFO("recvFile", "Client-%d uploading file...", client_fd);
    LOG_INFO("recvFile", "FileName: %s FileSize: %lu DestPath: %s",
             file_info.file_name, file_info.file_size, file_info.dest_path);

    file_fd = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (file_fd == -1)
    {
        PRINT_ERROR("open file");
        return -1;
    }

    off_t remaining_bytes = file_info.file_size;
    while (remaining_bytes > 0)
    {
        bytes_received = recv(client_fd, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0)
        {
            PRINT_ERROR("recv file buffer");
            close(file_fd);
            return -1;
        }

        bytes_written = write(file_fd, buffer, bytes_received);
        if (bytes_written != bytes_received)
        {
            PRINT_ERROR("write file");
            close(file_fd);
            return -1;
        }

        remaining_bytes -= bytes_written;
    }

    LOG_INFO("recvFile", "%s uploaded!", file_info.file_name);

    close(file_fd);
    return 0;
}

int sendFile(int client_fd, const char *file_path)
{
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_sent;
    int file_fd;
    FileInfo_t file_info;

    file_fd = open(file_path, O_RDONLY);
    if (file_fd == -1)
    {
        PRINT_ERROR("open file");
        return -1;
    }

    getFileInfo(file_fd, file_path, ".", &file_info);

    bytes_sent = send(client_fd, &file_info, sizeof(FileInfo_t), 0);
    if (bytes_sent != sizeof(FileInfo_t))
    {
        PRINT_ERROR("send file info");
        close(file_fd);
        return -1;
    }

    while ((bytes_read = read(file_fd, buffer, BUFFER_SIZE)) > 0)
    {
        bytes_sent = send(client_fd, buffer, bytes_read, 0);
        if (bytes_sent != bytes_read)
        {
            PRINT_ERROR("send file buffer");
            close(file_fd);
            return -1;
        }
    }

    if (bytes_read == -1)
    {
        PRINT_ERROR("read file");
        close(file_fd);
        return -1;
    }

    close(file_fd);
    return 0;
}