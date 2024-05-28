#ifndef __CLI_TRANSFILE_H
#define __CLI_TRANSFILE_H

#include "utils.h"

#define BUFFER_SIZE 4096

typedef struct
{
    char file_name[MAX_PATH_LEN];
    long file_size;
    char md5[33];
    bool is_complete;
    long offset; // 不知道为什么不能用off_t类型
} FileInfo_t;

int uploadFile(int socket_fd, const char *file_path, const char *dest_path);
int downloadFile(int socket_fd, const char *file_path, const char *save_path);

#endif /* __CLI_TRANSFILE_H */