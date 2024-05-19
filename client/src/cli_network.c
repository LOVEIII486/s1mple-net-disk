#include "cli_network.h"

#include <sys/socket.h> // 套接字 API
#include <netinet/in.h> // Internet 地址族
#include <arpa/inet.h>  // 定义 inet_addr

#include <sys/stat.h>
#include <sys/sendfile.h>
#include <sys/mman.h>
#include <fcntl.h>

static int socket_fd = -1;

bool initClientTcp(const char *server_ip, const char *server_port)
{
    struct sockaddr_in server_addr;

    // 创建套接字
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0)
    {
        perror("socket creation failed");
        return false;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(server_port));
    server_addr.sin_addr.s_addr = inet_addr(server_ip);

    // 连接到服务器
    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("connection failed");
        close(socket_fd);
        return false;
    }

    return true;
}

void closeClientTcp()
{
    if (socket_fd >= 0)
    {
        close(socket_fd);
        socket_fd = -1;
    }
}

static int getFileInfo(int file_fd, char *file_path, FileInfo_t *file_info)
{
    struct stat file_stat;
    fstat(file_fd, &file_stat);
    FileInfo_t file_info;

    char *file_name = strrchr(file_path, '/');
    if (file_name)
    {
        file_name++; // 跳过 '/'
    }
    else
    {
        file_name = file_path; // 文件路径中没有 '/'
    }

    strncpy(file_info->file_name, file_name, sizeof(file_info->file_name) - 1);
    file_info->file_name[sizeof(file_info->file_name) - 1] = '\0';
    file_info->file_size = file_stat.st_size;

    return 0;
}

bool uploadFile(const char *file_path)
{
    int fd = open(file_path, O_RDONLY);
    if (fd < 0)
    {
        PRINT_ERROR("failed to open file");
        return false;
    }

    FileInfo_t file_info;
    getFileInfo(fd, file_path, &file_info);

    // 发送文件信息结构体
    if (write(socket_fd, &file_info, sizeof(file_info)) != sizeof(file_info))
    {
        PRINT_ERROR("failed to send file info");
        close(fd);
        return false;
    }

    // 使用 sendfile 发送文件数据
    off_t offset = 0;
    ssize_t sent_bytes;
    while (offset < file_info.file_size)
    {
        sent_bytes = sendfile(socket_fd, fd, &offset, file_info.file_size - offset);
        if (sent_bytes <= 0)
        {
            PRINT_ERROR("failed to send file");
            close(fd);
            return false;
        }
    }

    close(fd);
    return true;
}

bool downloadFile(const char *file_path, const char *dest_Path)
{
    int fd = open(dest_Path, O_WRONLY | O_CREAT, 0644);
    if (fd < 0)
    {
        perror("open file failed");
        return false;
    }

    char buffer[BUFFER_SIZE];
    ssize_t read_bytes;
    while ((read_bytes = read(socket_fd, buffer, sizeof(buffer))) > 0)
    {
        if (write(fd, buffer, read_bytes) != read_bytes)
        {
            perror("write failed");
            close(fd);
            return false;
        }
    }

    if (read_bytes < 0)
    {
        perror("read failed");
        close(fd);
        return false;
    }

    close(fd);
    return true;
}