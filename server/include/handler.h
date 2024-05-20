#ifndef __HANDLER_H
#define __HANDLER_H

#include "utils.h"

#define MAX_NAME_LEN 256
#define MAX_PATH_LEN 256
#define BUFFER_SIZE 4096

typedef struct
{
    char file_name[MAX_NAME_LEN];
    off_t file_size;
    char dest_path[MAX_PATH_LEN];
} FileInfo_t;

int recvFile(int client_fd, const char *dest_path);

int sendFile(int client_fd, const char *file_path);

void task_function(void *arg);

void handle_command(void *arg);

#endif /* __HANDLE_H */
