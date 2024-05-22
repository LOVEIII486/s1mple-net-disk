#ifndef __TRANSFILE_H
#define __TRANSFILE_H

#include "utils.h"
#include "command.h"

typedef struct
{
    char file_name[MAX_NAME_LEN];
    off_t file_size;
    char dest_path[MAX_PATH_LEN];
} FileInfo_t;

void recvFile(void* arg);

void sendFile(void* arg);

#endif /* __TRANSFILE_H */
