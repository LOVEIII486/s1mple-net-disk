#ifndef __CLI_NETWORK_H
#define __CLI_NETWORK_H

#include "cli_utils.h"

typedef struct
{
    char file_name[MAX_NAME_LEN];
    off_t file_size;
} FileInfo_t;

bool initClientTcp(const char *server_ip, const char *server_port);
void closeClientTcp();

bool uploadFile(const char *file_path);

#endif /* __CLI_NETWORK_H */