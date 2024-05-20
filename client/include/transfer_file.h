#ifndef __TRANSFER_FILE_H
#define __TRANSFER_FILE_H

#include "cli_utils.h"
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/sendfile.h>
#include <sys/mman.h>
#include <fcntl.h>

typedef struct
{
    char file_name[MAX_NAME_LEN];
    off_t file_size;
    char dest_path[MAX_PATH_LEN];
} FileInfo_t;

int uploadFile(int socket_fd, const char *file_path, const char *dest_path);
int downloadFile(int socket_fd, const char *save_path);

#endif /* __TRANSFER_FILE_H */