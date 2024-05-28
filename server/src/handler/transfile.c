#include "handler/transfile.h"
#include "logger.h"
#include "handler/command.h"
#include "network.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sendfile.h>
#include <sys/mman.h>
#include <fcntl.h>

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

    strncpy(file_info->file_name, file_name, MAX_PATH_LEN - 1);
    file_info->file_name[MAX_PATH_LEN - 1] = '\0';
    file_info->file_size = file_stat.st_size;
    file_info->offset = 0;
    file_info->is_complete = false;

    memset(file_info->md5, 0, sizeof(file_info->md5)); // 未来实现计算文件MD5

    return 0;
}

int clientUploadFile(void *arg)
{
    // Client_t *client = (Client_t *)arg;
    // 这里要建立数据库连接还需要额外的传入config参数，如何使用一个arg传入？
    return 0;
}

int clientDownloadFile(void *arg)
{
    return 0;
}

// 在该函数中插入tranfiles_info信息
void recvFile(void *arg)
{
    ssize_t bytes_received, bytes_written;
    FileInfo_t file_info;
    Command_t *cmd = (Command_t *)arg;
    bytes_received = recv(cmd->client_fd, &file_info, sizeof(FileInfo_t), MSG_WAITALL);
    if (bytes_received != sizeof(FileInfo_t))
    {
        PRINT_ERROR("recv file_info");
        return;
    }

    LOG_INFO("recvFile", "Client-%d uploading file...", cmd->client_fd);
    LOG_INFO("recvFile", "FileName: %s FileSize: %lu",
             file_info.file_name, file_info.file_size);

    int file_fd = open(cmd->arg2, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (file_fd == -1)
    {
        PRINT_ERROR("open file");
        return;
    }

    char buffer[BUFFER_SIZE];
    off_t remaining_bytes = file_info.file_size;
    while (remaining_bytes > 0)
    {
        bytes_received = recv(cmd->client_fd, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0)
        {
            PRINT_ERROR("recv file buffer");
            close(file_fd);
            return;
        }

        bytes_written = write(file_fd, buffer, bytes_received);
        if (bytes_written != bytes_received)
        {
            PRINT_ERROR("write file");
            close(file_fd);
            return;
        }

        remaining_bytes -= bytes_written;
    }

    LOG_INFO("recvFile", "%s uploaded!", file_info.file_name);
    PRINT_INFO("%s uploaded!", file_info.file_name);

    close(file_fd);
    return;
}
void sendFile(void *arg)
{
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_sent;
    int file_fd;
    FileInfo_t file_info;

    Command_t *cmd = (Command_t *)arg;

    file_fd = open(cmd->arg1, O_RDONLY);
    if (file_fd == -1)
    {
        PRINT_ERROR("open file");
        return;
    }

    getFileInfo(file_fd, cmd->arg2, ".", &file_info);

    bytes_sent = send(cmd->client_fd, &file_info, sizeof(FileInfo_t), 0);
    if (bytes_sent != sizeof(FileInfo_t))
    {
        PRINT_ERROR("send file info");
        close(file_fd);
        return;
    }

    while ((bytes_read = read(file_fd, buffer, BUFFER_SIZE)) > 0)
    {
        bytes_sent = send(cmd->client_fd, buffer, bytes_read, 0);
        if (bytes_sent != bytes_read)
        {
            PRINT_ERROR("send file buffer");
            close(file_fd);
            return;
        }
    }

    if (bytes_read == -1)
    {
        PRINT_ERROR("read file");
        close(file_fd);
        return;
    }

    LOG_INFO("sendFile", "%s sent to client!", file_info.file_name);
    PRINT_INFO("%s downloaded!", file_info.file_name);

    close(file_fd);
}
