#ifndef __CLI_AUTH_H
#define __CLI_AUTH_H

#include "utils.h"
#include "cli_network.h"

typedef struct
{
    char pwd[MAX_PATH_LEN];
    char name[256];
    char password[256];
    bool if_login;
} UserInfo_t;

int authMenu(int socket_fd, UserInfo_t *user);

#endif /* __CLI_AUTH_H */