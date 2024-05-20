#ifndef __CLI_TRANSFILE_H
#define __CLI_TRANSFILE_H

#include "cli_utils.h"

typedef struct
{
    char file_name[MAX_NAME_LEN];
    off_t file_size;
    char dest_path[MAX_PATH_LEN];
} FileInfo_t;

int uploadFile(int socket_fd, const char *file_path, const char *dest_path);
int downloadFile(int socket_fd, const char *save_path);

#endif /* __CLI_TRANSFILE_H */