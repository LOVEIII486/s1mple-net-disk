#ifndef __TRANSFILE_H
#define __TRANSFILE_H

#include "utils.h"
#include "db/db.h"


#define BUFFER_SIZE 4096

typedef struct
{
    char file_name[MAX_PATH_LEN];
    off_t file_size;
    char md5[33];
    bool is_complete;
    long offset; // 不知道为什么不能用off_t类型
} FileInfo_t;

void recvFile(void *arg);

void sendFile(FileInfo_t *file_info, int tunnel_fd, MYSQL *conn);
#endif /* __TRANSFILE_H */
