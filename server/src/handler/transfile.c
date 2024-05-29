#include "db/file.h"
#include "handler/transfile.h"
#include "logger.h"
#include "handler/command.h"
#include "network.h"
#include "db/db.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sendfile.h>
#include <sys/mman.h>
#include <fcntl.h>
#include "db/file.h"

void clientUploadFile(void *arg)
{
    Client_t *client = (Client_t *)arg;
    FileInfo_t file_info;
    ssize_t bytes_received;
    bytes_received = recv(client->tunnel_fd, &file_info, sizeof(FileInfo_t), MSG_WAITALL);
    if (bytes_received != sizeof(FileInfo_t))
    {
        PRINT_ERROR("recv file_info");
        return;
    }
    LOG_INFO("recvFile", "Client-%d uploading file...", client->tunnel_fd);
    LOG_INFO("recvFile", "FileName: %s FileSize: %lu",
             file_info.file_name, file_info.file_size);

    // 查询文件表里是否有该实际文件
    char sql_select[512] = {0};
    MYSQL_RES *result = NULL;
    MYSQL_ROW row;
    MYSQL *conn = threadConnectDB();

    // 获取用户id
    sprintf(sql_select, "select user_id from users where username = '%s'", client->user_info.name);
    result = excutesql(sql_select, conn);
    row = mysql_fetch_row(result);
    int user_id = atoi(row[0]);
    mysql_free_result(result);

    sprintf(sql_select, "select user_id, file_name, hash, is_del from files where hash = '%s'", file_info.md5);
    result = excutesql(sql_select, conn);
    row = mysql_fetch_row(result);
    if (row == NULL)
    {
        recvFile(&file_info, client->tunnel_fd);
        insertfiles(client, conn, file_info.file_name, 2, file_info.file_size, file_info.md5);
    }
    else
    {
        while (row != NULL)
        {
            if (atoi(row[0]) == user_id && atoi(row[3]) == 0)
            {
                break;
            }
            if (atoi(row[0]) == user_id && atoi(row[3]) == 1)
            {
                // 修改对应is_del
                char sql_update[1024] = {0};
                char path[512] = {0};
                sprintf(path, "%s%s", client->cur_path, file_info.file_name);
                sprintf(sql_update, "update files set is_del = 0 where user_id = %d and file_path = '%s'", user_id, path);
                mysql_free_result(result);
                result = excutesql(sql_select, conn);
            }
            row = mysql_fetch_row(result);
        }
        mysql_free_result(result);
        if (row == NULL)
        {
            insertfiles(client, conn, file_info.file_name, 2, file_info.file_size, file_info.md5);
        }
    }
    closeDB(conn);
    return;
}

// 在该函数中插入tranfiles_info信息
void clientDownloadFile(void *arg)
{
    Client_t *client = (Client_t *)arg;
    FileInfo_t fileinfo, fileinfo_send;
    memset(&fileinfo_send, 0, sizeof(FileInfo_t));
    recv(client->tunnel_fd, &fileinfo, sizeof(fileinfo), MSG_WAITALL);
    memcpy(fileinfo_send.file_name, fileinfo.file_name, sizeof(fileinfo.file_name));

    // 查询文件表里是否有该实际文件
    char sql_select[1024] = {0};
    char sql_insert[512] = {0};
    char sql_update[512] = {0};

    MYSQL *conn = threadConnectDB();
    MYSQL_RES *result = NULL;
    MYSQL_ROW row;

    char file_path[512] = {0};
    sprintf(file_path, "%s%s", client->cur_path, fileinfo_send.file_name);
    sprintf(sql_select, "select file_id, file_size, hash from files where file_path = '%s'", file_path);
    result = excutesql(sql_select, conn);
    row = mysql_fetch_row(result);
    if (row == NULL)
    {
        // 没有该文件，下载信息错误
        send(client->tunnel_fd, &fileinfo_send, sizeof(fileinfo_send), 0);
        return;
    }
    else
    {
        fileinfo_send.file_size = atol(row[1]);
        memcpy(fileinfo_send.md5, row[2], sizeof(fileinfo_send.md5));

        // 获取用户id
        memset(sql_select, 0, sizeof(sql_select));
        sprintf(sql_select, "select user_id from users where username = '%s'", client->user_info.name);
        LOG_DEBUG("transfile", "%s", sql_select);
        result = excutesql(sql_select, conn);
        row = mysql_fetch_row(result);
        int user_id = atoi(row[0]);

        // 获取偏移值
        off_t offset;
        memset(sql_select, 0, sizeof(sql_select));
        sprintf(sql_select, "select offset from transfile_info where hash = '%s' and user_id = %d", fileinfo_send.md5, user_id);
        LOG_DEBUG("transfile", "%s", sql_select);

        result = excutesql(sql_select, conn);
        row = mysql_fetch_row(result);
        if (row == NULL)
        {
            offset = 0;
        }
        else
        {
            offset = atol(row[0]);
        }
        fileinfo_send.offset = offset;
        send(client->tunnel_fd, &fileinfo_send, sizeof(fileinfo_send), 0);
        sendFile(&fileinfo_send, client->tunnel_fd);
        // 根据file_info的标记位选择是在tranfile表中插入数据还是在files表中插入数据
        if (fileinfo_send.is_complete)
        {
            // 完成发送
            PRINT_DEBUG("insert");
        }
        else
        {
            memset(sql_select, 0, sizeof(sql_select));
            // 查询在transfile表中是否存在上次没传完的
            sprintf(sql_select, "select transfer_id from transfile_info where hash = '%s'", fileinfo_send.md5);
            PRINT_DEBUG("sql: %s", sql_select);
            result = excutesql(sql_select, conn);
            row = mysql_fetch_row(result);
            if (row == NULL)
            {
                // 在tranfiles表中保留数据
                sprintf(sql_insert, "insert into transfile_info (status, offset, total_size, hash) values(%d, %ld, %ld, '%s')",
                        2, fileinfo_send.offset, fileinfo_send.file_size, fileinfo_send.md5);
                excutesql(sql_insert, conn);
            }
            else
            {
                int transfer_id = atoi(row[0]);
                sprintf(sql_update, "update transfile_info set offset = %ld where transfer_id = %d", fileinfo_send.offset, transfer_id);
            }
        }
    }
    closeDB(conn);
    return;
}

void recvFile(FileInfo_t *file_info, int tunnel_fd)
{
    ssize_t bytes_received, bytes_written;
    int file_fd = open(file_info->md5, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (file_fd == -1)
    {
        PRINT_ERROR("open file");
        return;
    }

    char buffer[BUFFER_SIZE];
    off_t remaining_bytes = file_info->file_size;
    while (remaining_bytes > 0)
    {
        bytes_received = recv(tunnel_fd, buffer, BUFFER_SIZE, 0);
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

    close(file_fd);
    return;
}

void sendFile(FileInfo_t *file_info, int tunnel_fd)
{
    ssize_t bytes_sent;
    int file_fd;

    file_fd = open(file_info->md5, O_RDONLY);
    if (file_fd == -1)
    {
        PRINT_ERROR("open file");
        file_info->is_complete = false;
        return;
    }

    struct stat stat_file;
    fstat(file_fd, &stat_file);

    bytes_sent = sendfile(tunnel_fd, file_fd, &(file_info->offset), stat_file.st_size);
    if (bytes_sent != stat_file.st_size)
    {
        file_info->offset = file_info->offset + bytes_sent;
        file_info->is_complete = false;
        return;
    }

    LOG_INFO("sendFile", "%s sent to client!", file_info->file_name);
    PRINT_INFO("%s downloaded!", file_info->file_name);
    file_info->is_complete = true;
    close(file_fd);
}
