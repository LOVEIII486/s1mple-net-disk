#ifndef __TRANSFILE_H
#define __TRANSFILE_H

#include "utils.h"

typedef struct
{
    char file_name[MAX_NAME_LEN];
    off_t file_size;
    char dest_path[MAX_PATH_LEN];
} FileInfo_t;

int recvFile(int client_fd, const char *dest_path);

int sendFile(int client_fd, const char *file_path);

#endif /* __TRANSFILE_H */
